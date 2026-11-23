// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TopDownCameraActor.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class GAMEPLAYLAB_API ATopDownCameraActor : public AActor
{
	GENERATED_BODY()

public:
	ATopDownCameraActor();

	/**
	 * PlayerController가 현재 프레임의 카메라 이동 입력을 전달합니다.
	 */
	void SetMoveInput(const FVector2D& InMoveInput);
	
	/** 이 액터가 ViewTarget일 때 사용할 카메라 정보를 반환합니다. */
	virtual void CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult) override;
	
	virtual void Tick(float DeltaSeconds) override;
	
protected:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USceneComponent> SceneRoot;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArmComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> CameraComponent;
	
	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = "0"))
	float MoveSpeed = 1500.f;
	
private:
	FVector2D MoveInput = FVector2D::ZeroVector;
};
