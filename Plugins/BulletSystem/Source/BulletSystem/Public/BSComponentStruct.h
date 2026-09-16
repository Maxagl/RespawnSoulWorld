#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "Engine/DataTable.h"
#include "BSComponentStruct.generated.h"

class ABsBullet;

/** Common base type for all bullet-component configuration structs. */
USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSComponentConfig
{
	GENERATED_BODY()
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSCurveComponentConfig : public FBSComponentConfig
{
	GENERATED_BODY()

    /** The curve that defines the homing behavior over time, 绝对加速度 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TObjectPtr<UCurveFloat> HomingCurve;

    /** The curve that defines the speed variation over time， 相对Speed的值 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TObjectPtr<UCurveFloat> SpeedCurve;
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSFaceTargetComponentConfig : public FBSComponentConfig
{
    GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	float RotateSpeed = 10.f;
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSLaserComponentConfig : public FBSComponentConfig
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	float LaserLength = 1000.0f;
};

/** One child bullet spawned after a delay measured from the parent's BeginPlay. */
USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSDelayedSpawnEntry
{
	GENERATED_BODY()

	/** Zero schedules the spawn for the next timer tick, after initialization. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (ClampMin = "0.0", Units = "s"))
	float Delay = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (RowType = "/Script/BulletSystem.BsBulletData"))
	FDataTableRowHandle BulletData;

	/** Optional; an unset class uses ABsBullet. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TSubclassOf<ABsBullet> BulletClass;
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBSEmitterComponentConfig : public FBSComponentConfig
{
	GENERATED_BODY()

	/** Every entry fires once; delays are independent, not cumulative. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (TitleProperty = "Delay"))
	TArray<FBSDelayedSpawnEntry> SpawnEntries;
};

