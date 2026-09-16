// Zhaobang Liu All Rights Reserved

#include "BCBlueprintFunctionLibrary.h"

#include "BsBullet.h"

ABsBullet* UBSBlueprintFunctionLibrary::SpawnBullet(UObject* WorldContextObject, TSubclassOf<ABsBullet> BulletClass, FTransform SpawnTransform, const FBsBulletData& BulletData, FVector Direction, USceneComponent* TargetComponent, AActor * Owner, APawn* Instigator)
{
	if (!IsValid(WorldContextObject) || !BulletClass)
	{
		return nullptr;
	}

	UWorld* World = WorldContextObject->GetWorld();
	if (!IsValid(World))
	{
		return nullptr;
	}

	ABsBullet* Bullet = World->SpawnActorDeferred<ABsBullet>(
		BulletClass,
		SpawnTransform,
		Owner,
		Instigator,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

	if (!IsValid(Bullet))
	{
		return nullptr;
	}

	Bullet->Init(BulletData, SpawnTransform, Direction, TargetComponent);
	Bullet->FinishSpawning(SpawnTransform);

	return Bullet;
}
