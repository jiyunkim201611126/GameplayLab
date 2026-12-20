// Fill out your copyright notice in the Description page of Project Settings.

#include "Vision2DCharacter.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Vision2D/Vision/Vision2DSourceComponent.h"

AVision2DCharacter::AVision2DCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	UCharacterMovementComponent* MovementComponent = GetCharacterMovement();
	MovementComponent->bOrientRotationToMovement = true;
	MovementComponent->RotationRate = FRotator(0.f, 720.f, 0.f);
	MovementComponent->MaxWalkSpeed = 600.f;
	
	Vision2DSourceComponent = CreateDefaultSubobject<UVision2DSourceComponent>(TEXT("Vision2DSourceComponent"));
}
