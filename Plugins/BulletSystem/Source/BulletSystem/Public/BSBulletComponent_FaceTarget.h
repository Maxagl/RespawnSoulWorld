// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "BSBulletComponent.h"
#include "BSBulletComponent_FaceTarget.generated.h"

/**
 *
 */
UCLASS()
class BULLETSYSTEM_API UBSBulletComponent_FaceTarget : public UBSBulletComponent
{
	GENERATED_BODY()
public:

    UBSBulletComponent_FaceTarget();

    virtual void InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData) override;

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	float RotateSpeed = 360.f; // degrees per second
};
