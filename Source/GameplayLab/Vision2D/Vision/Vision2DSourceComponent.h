// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vision2DSourceComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAMEPLAYLAB_API UVision2DSourceComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
	float GetVisionRadius() const;
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Vision", meta = (ClampMin = "0.0", Units = "cm"))
	float VisionRadius = 1000.f;
};
