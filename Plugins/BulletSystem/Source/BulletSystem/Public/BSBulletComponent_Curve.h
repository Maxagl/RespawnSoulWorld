// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "BSBulletComponent.h"
#include "BSBulletComponent_Curve.generated.h"

class ABsBullet;

/**
 *
 */
UCLASS()
class BULLETSYSTEM_API UBSBulletComponent_Curve : public UBSBulletComponent
{
	GENERATED_BODY()

public:
	UBSBulletComponent_Curve();

	// ~Begin UBSBulletComponent interface
	virtual void InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData) override;
	// ~End UBSBulletComponent interface

	void NativeInit(UCurveFloat* InVelocityCurve, UCurveFloat* InHomingCurve, float InOwnerLifeTime);

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	TObjectPtr<UCurveFloat>	  VelocityCurve;
	TObjectPtr<UCurveFloat>	  HomingCurve;

	float OwnerLifeTime{ 0.f };
	float PassedTime{ 0.f };

	float CurrentVelocityScale{ 1.f };
	float CurrentHomingAcceleration{ 0.f };
};
