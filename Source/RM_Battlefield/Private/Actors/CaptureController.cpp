#include "Actors/CaptureController.h"
#include "Actors/Hikcamera.h"
#include "Blueprint/UserWidget.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/GameUserSettings.h"
#include "TimerManager.h"

struct ACaptureController::FImpl
{
	ACaptureController& Self;

	TMap<uint8, TObjectPtr<AHikcamera>> Hikcameras;
	TObjectPtr<AHikcamera> CurrentCamera = nullptr;

	TObjectPtr<UUserWidget> UI;

	FTimerHandle CaptureTimer;

	auto SwitchByIndex(uint8 Index)
	{
		if (Hikcameras.Contains(Index))
		{
			CurrentCamera = Hikcameras[Index];
			UE_LOG(LogTemp, Log, TEXT("Switch to camera %02d"), Index);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to switch with index %02d"), Index);
		}
	}

	auto GetAvaliableIndex() const
	{
		auto Array = TArray<uint8>{};
		auto Count = Hikcameras.GetKeys(Array);

		UE_LOG(LogTemp, Log, TEXT("Get %d avaliable indices"), Count);
		return Array;
	}

	auto UpdateCapture()
	{
		if (CurrentCamera)
		{
			CurrentCamera->CaptureOnce();
		}
	}

	auto BeginPlay()
	{
		{ // Interactive Config
			Self.bShowMouseCursor = true;

			auto InputMode = FInputModeUIOnly{};
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

			Self.SetInputMode(InputMode);

			if (auto Viewport = Self.GetWorld()->GetGameViewport())
			{
				Viewport->SetMouseCaptureMode(EMouseCaptureMode::NoCapture);
			}

			if (auto Setting = UGameUserSettings::GetGameUserSettings())
			{
				Setting->SetFullscreenMode(EWindowMode::Windowed);
				Setting->ApplySettings(false);
			}
		}
		{ // Hikcameras Init
			Hikcameras.Empty();

			const auto* World = Self.GetWorld();
			for (auto It = TActorIterator<AHikcamera>{World}; It; ++It)
			{
				const auto Index = It->Index;
				if (Hikcameras.Contains(Index))
				{
					UE_LOG(LogTemp, Warning, TEXT("Repeat index %02d"), Index);
				}
				Hikcameras.Add(Index, *It);

				CurrentCamera = *It;
			}
		}

		constexpr auto kName = TEXT("/Game/BPs/BP_UI_Monitor.BP_UI_Monitor_C");
		if (auto* Class = LoadClass<UUserWidget>(nullptr, kName))
		{
			UI = CreateWidget(&Self, Class);
			UI->AddToViewport();
		}

		if (auto* World = Self.GetWorld())
		{
			World->GetTimerManager().SetTimer(
				CaptureTimer,
				[this]() {
					if (CurrentCamera)
					{
						CurrentCamera->CaptureOnce();
					}
				},
				1.0 / 10, true);
		}
	}

	auto SetupInputComponent()
	{
	}
};

ACaptureController::ACaptureController()
{
	Pimpl = new FImpl{*this};
}

auto ACaptureController::SwitchByIndex(uint8 Index) -> void
{
	Pimpl->SwitchByIndex(Index);
}
auto ACaptureController::GetAvaliableIndex() const -> TArray<uint8>
{
	return Pimpl->GetAvaliableIndex();
}
auto ACaptureController::UpdateCapture() -> void
{
	Pimpl->UpdateCapture();
}

auto ACaptureController::BeginDestroy() -> void
{
	delete Pimpl;
	Super::BeginDestroy();
}
auto ACaptureController::BeginPlay() -> void
{
	Super::BeginPlay();
	Pimpl->BeginPlay();
}
auto ACaptureController::SetupInputComponent() -> void
{
	Super::SetupInputComponent();
	Pimpl->SetupInputComponent();
}
