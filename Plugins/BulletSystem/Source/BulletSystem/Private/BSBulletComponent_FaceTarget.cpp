// Zhaobang Liu All Rights Reserved

#include "BSBulletComponent_FaceTarget.h"

#include "BsBullet.h"
#include "BSComponentStruct.h"

UBSBulletComponent_FaceTarget::UBSBulletComponent_FaceTarget()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UBSBulletComponent_FaceTarget::InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData)
{
	Super::InitComponent(ComponentConfig, BulletData);
	RotateSpeed = ComponentConfig.Get<FBSFaceTargetComponentConfig>().RotateSpeed;
}

void UBSBulletComponent_FaceTarget::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (!CurrentTarget.IsValid() || !Owner.IsValid())
	{
		return;
	}

	FVector Direction = CurrentTarget->GetComponentLocation() - Owner->GetActorLocation();
	Direction.Normalize();

    FRotator TargetRotation = Direction.Rotation();

    FRotator CurrentRotation = Owner->GetActorRotation();
	CurrentRotation = FMath::RInterpConstantTo(CurrentRotation, TargetRotation, DeltaTime, RotateSpeed);

	Owner->SetActorRotation(CurrentRotation);
}
