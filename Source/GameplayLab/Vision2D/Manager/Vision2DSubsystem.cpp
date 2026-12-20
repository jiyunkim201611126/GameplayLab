// Fill out your copyright notice in the Description page of Project Settings.

#include "Vision2DSubsystem.h"

#include "Engine/Canvas.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Vision2D/Vision/Vision2DSourceComponent.h"

void UVision2DSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (VisionMaskMaterial && VisionRenderTarget)
	{
		UpdateVisionMask();
	}
}

TStatId UVision2DSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UVision2DSubsystem, STATGROUP_Tickables);
}

void UVision2DSubsystem::Register(UVision2DSourceComponent* Source)
{
	if (!Source || Source->GetWorld() != GetWorld())
	{
		return;
	}
	
	Sources.AddUnique(Source);
}

void UVision2DSubsystem::Unregister(UVision2DSourceComponent* Source)
{
	Sources.RemoveSingleSwap(Source);
}

void UVision2DSubsystem::StartMaskUpdates(UMaterialInterface* MaskMaterial, UTextureRenderTarget2D* Target)
{
	if (!IsValid(MaskMaterial) || !IsValid(Target))
	{
		return;
	}
	
	VisionMaskMaterial = MaskMaterial;
	VisionRenderTarget = Target;
}

void UVision2DSubsystem::UpdateVisionMask()
{
	// Post Process 머티리얼과 동일한 월드 범위 사용합니다.
	constexpr float MaskMinXY = -2500.f;
	constexpr float MaskSize = 5000.f;
	
	// 이전 프레임의 시야 마스크를 초기화합니다.
	UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(), VisionRenderTarget, FLinearColor::Black);
	
	UCanvas* Canvas = nullptr;
	FVector2D CanvasSize;
	FDrawToRenderTargetContext Context;
	
	// 여러 시야 소스를 그리기 위한 Canvas를 준비합니다.
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(GetWorld(), VisionRenderTarget, Canvas, CanvasSize, Context);
	if (!Canvas)
	{
		return;
	}
	
	for (const auto& Source : Sources)
	{
		const UVision2DSourceComponent* SourceComponent = Source.Get();
		
		if (!SourceComponent || !SourceComponent->GetOwner() || SourceComponent->GetVisionRadius() <= 0.f)
		{
			continue;
		}
		
		// 시야 중심의 월드 좌표를 Canvas 픽셀 좌표로 변환합니다.
		const FVector Location = Source->GetOwner()->GetActorLocation();
		const FVector2D CenterUV(
			(Location.X - MaskMinXY) / MaskSize,
			(Location.Y - MaskMinXY) / MaskSize);
		const FVector2D Center = CenterUV * CanvasSize;
		
		// 월드 기준 반경을 Canvas 픽셀 단위로 변환합니다.
		const FVector2D Radius = CanvasSize * (SourceComponent->GetVisionRadius() / MaskSize);
		
		// 원을 포함하는 사각형의 좌측 상단 위치와 크기를 구합니다.
		const FVector2D DrawPosition = Center - Radius;
		const FVector2D DrawSize = Radius * 2.f;
		
		// 해당 소스의 시야를 Canvas에 그립니다.
		Canvas->K2_DrawMaterial(VisionMaskMaterial, DrawPosition, DrawSize, FVector2D::ZeroVector);
	}
	
	// 누적된 그리기 작업을 완료합니다.
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(GetWorld(), Context);
}
