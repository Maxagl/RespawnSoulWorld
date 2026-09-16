// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "BSBulletComponent.h"
#include "BSBulletComponent_Laser.generated.h"

/**
 *
 */
UCLASS()
class BULLETSYSTEM_API UBSBulletComponent_Laser : public UBSBulletComponent
{
	GENERATED_BODY()

public:
	UBSBulletComponent_Laser();  

	virtual void InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData) override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	float LaserLength = 1000.0f;
};
