#include "Actors/Hikcamera.h"
#include "Components/SceneCaptureComponent2D.h"

AHikcamera::AHikcamera()
{
	if (auto Component = GetCaptureComponent2D())
	{
		Component->bCaptureEveryFrame = false;
		Component->bCaptureOnMovement = false;
	}
}

auto AHikcamera::CaptureOnce() -> void
{
	if (auto Component = GetCaptureComponent2D())
	{
		Component->CaptureScene();
		// UE_LOG(LogTemp, Log, TEXT("[%02d] capture once"), Index);
	}
}
