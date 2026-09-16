// Zhaobang Liu All Rights Reserved

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"
#include "BSBulletComponent.generated.h"

struct FBsBulletData;
struct FInstancedStruct;

class ABsBullet;

UCLASS(Abstract)
class BULLETSYSTEM_API UBSBulletComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData);

	void OnBulletTargetSet(USceneComponent* Target);

protected:
	TWeakObjectPtr<ABsBullet>		Owner;
	TWeakObjectPtr<USceneComponent> CurrentTarget;
};
