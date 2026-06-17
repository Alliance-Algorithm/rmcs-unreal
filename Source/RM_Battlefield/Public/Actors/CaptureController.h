#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "CaptureController.generated.h"

/**
 *
 */
UCLASS()
class RM_BATTLEFIELD_API ACaptureController : public APlayerController
{
	GENERATED_BODY()

public:
	ACaptureController();

	UFUNCTION(BlueprintCallable, Category = "RM")
	void SwitchByIndex(uint8 Index);

	UFUNCTION(BlueprintCallable, Category = "RM")
	TArray<uint8> GetAvaliableIndex() const;

	UFUNCTION(BlueprintCallable, Category = "RM")
	void UpdateCapture();

	virtual auto BeginDestroy() -> void override;

	virtual auto BeginPlay() -> void override;
	virtual auto SetupInputComponent() -> void override;

private:
	struct FImpl;
	FImpl* Pimpl;
};
