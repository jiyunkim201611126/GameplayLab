// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Vision2DSubsystem.generated.h"

class UVision2DSourceComponent;

UCLASS()
class GAMEPLAYLAB_API UVision2DSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	void Register(UVision2DSourceComponent* Source);
	void Unregister(UVision2DSourceComponent* Source);
	
private:
	TArray<TWeakObjectPtr<UVision2DSourceComponent>> Sources;
};
