// Fill out your copyright notice in the Description page of Project Settings.

#include "Vision2DSourceComponent.h"

#include "Vision2D/Manager/Vision2DSubsystem.h"

void UVision2DSourceComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (UVision2DSubsystem* Vision2DSubsystem = GetWorld()->GetSubsystem<UVision2DSubsystem>())
	{
		Vision2DSubsystem->Register(this);
	}
}

void UVision2DSourceComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UVision2DSubsystem* Vision2DSubsystem = GetWorld()->GetSubsystem<UVision2DSubsystem>())
	{
		Vision2DSubsystem->Unregister(this);
	}
	Super::EndPlay(EndPlayReason);
}

float UVision2DSourceComponent::GetVisionRadius() const
{
	return VisionRadius;
}
