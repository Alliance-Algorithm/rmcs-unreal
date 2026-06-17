#pragma once

#include "CoreMinimal.h"

#include "Engine/SceneCapture2D.h"

#include "Hikcamera.generated.h"

/**
 *
 */
UCLASS()
class RM_BATTLEFIELD_API AHikcamera : public ASceneCapture2D
{
	GENERATED_BODY()

public:
	AHikcamera();

	UPROPERTY(EditAnywhere, Category = "RM")
	uint8 Index;

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "RM")
	void CaptureOnce();
};
