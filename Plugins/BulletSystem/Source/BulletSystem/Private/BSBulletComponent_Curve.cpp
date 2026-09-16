// Zhaobang Liu All Rights Reserved

#include "BSBulletComponent_Curve.h"

#include "BsBullet.h"
#include "BSComponentStruct.h"

UBSBulletComponent_Curve::UBSBulletComponent_Curve()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UBSBulletComponent_Curve::InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData)
{
	Super::InitComponent(ComponentConfig, BulletData);
	NativeInit(ComponentConfig.Get<FBSCurveComponentConfig>().SpeedCurve, ComponentConfig.Get<FBSCurveComponentConfig>().HomingCurve, BulletData.LifeTime);
}

void UBSBulletComponent_Curve::NativeInit(UCurveFloat* InVelocityCurve, UCurveFloat* InHomingCurve, float InOwnerLifeTime)
{
	VelocityCurve = InVelocityCurve;
	HomingCurve = InHomingCurve;
	OwnerLifeTime = InOwnerLifeTime;
	PassedTime = 0.f;
	CurrentVelocityScale = 1.f;
	CurrentHomingAcceleration = 0.f;
}

void UBSBulletComponent_Curve::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (PassedTime < OwnerLifeTime)
	{
		PassedTime += DeltaTime;
	}
	else
	{
		return;
	}

	PassedTime += DeltaTime;

	if (VelocityCurve)
	{
		CurrentVelocityScale = VelocityCurve->GetFloatValue(PassedTime / OwnerLifeTime);
	}

	if (HomingCurve)
	{
		CurrentHomingAcceleration = HomingCurve->GetFloatValue(PassedTime / OwnerLifeTime);
	}

    if (Owner.IsValid())
	{
		Owner->UpdateSpeed(CurrentVelocityScale);
		Owner->UpdateHoming(CurrentHomingAcceleration);
	}
}
