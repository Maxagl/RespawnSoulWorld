// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "StructUtils/InstancedStruct.h"
#include "GameFramework/Actor.h"
#include "BSComponentStruct.h"
#include "BsBullet.generated.h"

struct FBSComponentConfig;

class UShapeComponent;
class UNiagaraSystem;
class UNiagaraComponent;
class UBSBulletComponent;
class UProjectileMovementComponent;

UENUM(BlueprintType)
enum class ECollisionType : uint8
{
	None,
	Box,
	Sphere,
	Capsule
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FCollisionData
{

	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	ECollisionType CollisionType = ECollisionType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (EditCondition = "CollisionType == ECollisionType::Box"))
	FVector BoxSize = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (EditCondition = "CollisionType == ECollisionType::Sphere"))
	float SphereRadius = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (EditCondition = "CollisionType == ECollisionType::Capsule"))
	float CapsuleRadius = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (EditCondition = "CollisionType == ECollisionType::Capsule"))
	float CapsuleHalfHeight = 0.f;
};

USTRUCT(BlueprintType)
struct FBSComponentData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TSubclassOf<UBSBulletComponent> BulletComponentClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet", meta = (BaseStruct = "/Script/BulletSystem.BSComponentConfig", ExcludeBaseStruct))
	FInstancedStruct BulletComponentConfig;
};

USTRUCT(BlueprintType)
struct BULLETSYSTEM_API FBsBulletData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	float Speed = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	float LifeTime = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	bool bIsHoming = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	FTransform LocalTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	FCollisionData Collision;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "BS|Bullet")
	TSoftObjectPtr<UStaticMesh> BulletMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TSoftObjectPtr<UNiagaraSystem> NiagaraTrailSystem;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TSoftObjectPtr<UNiagaraSystem> NiagaraCoreSystem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BS|Bullet")
	TArray<FBSComponentData> BulletComponents;
};

UCLASS()
class BULLETSYSTEM_API ABsBullet : public AActor
{
	GENERATED_BODY()

public:
	ABsBullet();

	UFUNCTION(BlueprintCallable, Category = "BS|Bullet")
	void Init(const FBsBulletData& BulletData, const FTransform& SpawnTransform, const FVector& VelocityDirection, USceneComponent* TargetComponent);

	UFUNCTION(BlueprintCallable, Category = "BS|Bullet")
	void SetBulletTarget(USceneComponent* TargetComponent);

	void UpdateSpeed(const float SpeedScale);
	void UpdateHoming(const float HomingPrecision);

	DECLARE_MULTICAST_DELEGATE_OneParam(FBulletTargetSetDelegate, USceneComponent* NewTarget);
	FBulletTargetSetDelegate OnBulletTargetSet;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BS|Bullet", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BS|Bullet", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UShapeComponent> ShapeComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BS|Bullet", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> BulletMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BS|Bullet", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNiagaraComponent> NiagaraCoreComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BS|Bullet", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNiagaraComponent> NiagaraTrailComponent;

	void RegisterCollisionComponents(const FCollisionData& CollisionData);
	void RegisterBulletComponents(const FBsBulletData& BulletData);
};
