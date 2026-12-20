// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Vision2DSubsystem.generated.h"

class UVision2DSourceComponent;

UCLASS()
class GAMEPLAYLAB_API UVision2DSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	
	void Register(UVision2DSourceComponent* Source);
	void Unregister(UVision2DSourceComponent* Source);
	
	// 시야 마스크 갱신에 필요한 머티리얼과 렌더 타깃을 설정합니다.
	UFUNCTION(BlueprintCallable, Category = "Vision")
	void StartMaskUpdates(UMaterialInterface* MaskMaterial, UTextureRenderTarget2D* Target);
	
private:
	void UpdateVisionMask();
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> VisionMaskMaterial;
	
	UPROPERTY(Transient)
	TObjectPtr<UTextureRenderTarget2D> VisionRenderTarget;
	
	TArray<TWeakObjectPtr<UVision2DSourceComponent>> Sources;
};
