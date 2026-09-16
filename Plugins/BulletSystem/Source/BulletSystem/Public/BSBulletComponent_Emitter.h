// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "BSBulletComponent.h"
#include "BSComponentStruct.h"
#include "TimerManager.h"
#include "BSBulletComponent_Emitter.generated.h"

/** Spawns each configured child bullet once, relative to the parent's current transform. */
UCLASS()
class BULLETSYSTEM_API UBSBulletComponent_Emitter : public UBSBulletComponent
{
	GENERATED_BODY()

public:
	virtual void InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(Transient)
	TArray<FBSDelayedSpawnEntry> SpawnEntries;

	TArray<FTimerHandle> SpawnTimers;

	void StartSpawnTimers();
	void ClearSpawnTimers();
	void SpawnEntry(int32 EntryIndex);
};
