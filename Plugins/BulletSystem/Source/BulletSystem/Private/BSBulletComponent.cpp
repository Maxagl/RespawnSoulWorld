// Zhaobang Liu All Rights Reserved

#include "BSBulletComponent.h"

#include "BsBullet.h"
#include "StructUtils/InstancedStruct.h"

// Called every frame
void UBSBulletComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UBSBulletComponent::InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData)
{
	Owner = MakeWeakObjectPtr(Cast<ABsBullet>(GetOwner()));
}

void UBSBulletComponent::OnBulletTargetSet(USceneComponent* Target)
{
	CurrentTarget = Target;
}
