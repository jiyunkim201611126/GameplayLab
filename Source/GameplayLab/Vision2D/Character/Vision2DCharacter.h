// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Vision2DCharacter.generated.h"

class UVision2DSourceComponent;

UCLASS()
class GAMEPLAYLAB_API AVision2DCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVision2DCharacter();
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UVision2DSourceComponent> Vision2DSourceComponent;
};
