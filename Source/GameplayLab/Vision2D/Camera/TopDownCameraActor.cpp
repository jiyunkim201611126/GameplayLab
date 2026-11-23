// Fill out your copyright notice in the Description page of Project Settings.

#include "TopDownCameraActor.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

ATopDownCameraActor::ATopDownCameraActor()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SceneRoot = CreateDefaultSubobject<USceneComponent>(FName("SceneRoot"));
	SetRootComponent(SceneRoot);
	
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(SceneRoot);
	
	SpringArmComponent->bDoCollisionTest = false;
	SpringArmComponent->TargetArmLength = 1500.f;
	SpringArmComponent->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(FName("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
}

void ATopDownCameraActor::SetMoveInput(const FVector2D& InMoveInput)
{
	MoveInput = InMoveInput;
}

void ATopDownCameraActor::CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult)
{
	CameraComponent->GetCameraView(DeltaTime, OutResult);
}

void ATopDownCameraActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	// 대각선 입력으로 이동 속도가 빨라지는 것을 방지합니다.
	const FVector2D ClampedInput = MoveInput.GetClampedToMaxSize(1.f);
	
	// 카메라의 Yaw를 기준으로 화면 위쪽과 오른쪽 방향을 계산합니다.
	const float CameraYaw = SpringArmComponent->GetComponentRotation().Yaw;
	
	const FRotator YawRotation(0.f, CameraYaw, 0.f);
	
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	const FVector Movement = (ForwardDirection * ClampedInput.Y + RightDirection * ClampedInput.X) * MoveSpeed * DeltaSeconds;
	
	AddActorWorldOffset(Movement);
	
	MoveInput = FVector2D::ZeroVector;
}
