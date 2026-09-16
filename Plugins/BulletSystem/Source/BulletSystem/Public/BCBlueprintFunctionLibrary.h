// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BCBlueprintFunctionLibrary.generated.h"

struct FBsBulletData;

class ABsBullet;

/**
 *
 */
UCLASS()
class BULLETSYSTEM_API UBSBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "BS|Bullet", meta = (WorldContext = "WorldContextObject", DefaultToSelf = "WorldContextObject"))
	static ABsBullet* SpawnBullet(UObject* WorldContextObject, TSubclassOf<ABsBullet> BulletClass, FTransform SpawnTransform, const FBsBulletData& BulletData, FVector Direction, USceneComponent * TargetComponent, AActor * Owner, APawn* Instigator);
};
