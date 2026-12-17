// Zhaobang Liu All Rights Reserved

#include "BsBullet.h"

#include "BSBulletComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ShapeComponent.h"
#include "Components/SphereComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/DataTable.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "NiagaraComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"


ABsBullet::ABsBullet()
{
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
}

void ABsBullet::Init(const FBsBulletData& BulletData, const FTransform& SpawnTransform, const FVector& VelocityDirection, USceneComponent* TargetComponent)
{
	RegisterCollisionComponents(BulletData.Collision);
	ProjectileMovementComponent->InitialSpeed = BulletData.Speed;
	ProjectileMovementComponent->MaxSpeed = BulletData.Speed;
	ProjectileMovementComponent->bIsHomingProjectile = BulletData.bIsHoming;
	ProjectileMovementComponent->Velocity = VelocityDirection * BulletData.Speed;
	ProjectileMovementComponent->ProjectileGravityScale = 0;
	SetLifeSpan(BulletData.LifeTime);

	SetActorTransform(BulletData.LocalTransform * SpawnTransform);

	const FSoftObjectPath MeshPath = BulletData.BulletMesh.ToSoftObjectPath();

	if (!MeshPath.IsNull())
	{
		UAssetManager::GetStreamableManager().RequestAsyncLoad(
			MeshPath,
			FStreamableDelegate::CreateWeakLambda(this, [this, BulletData]() {
				UStaticMesh* Mesh = BulletData.BulletMesh.Get();
				if (!Mesh)
				{
					return;
				}

				if (!BulletMeshComponent)
				{
					BulletMeshComponent = NewObject<UStaticMeshComponent>(
						this,
						TEXT("BulletMesh"));
					BulletMeshComponent->SetupAttachment(RootComponent);
					BulletMeshComponent->RegisterComponent();
				}

				BulletMeshComponent->SetStaticMesh(Mesh);
			}));
	}


    const FSoftObjectPath NiagaraPath = BulletData.NiagaraTrailSystem.ToSoftObjectPath();
	if (!NiagaraPath.IsNull())
	{
		UAssetManager::GetStreamableManager().RequestAsyncLoad(
			NiagaraPath,
			FStreamableDelegate::CreateWeakLambda(this, [this, BulletData]() {
				UNiagaraSystem* NiagaraSystem = BulletData.NiagaraTrailSystem.Get();
				if (!NiagaraSystem)
				{
					return;
				}
				if (!NiagaraTrailComponent)
				{
					NiagaraTrailComponent = NewObject<UNiagaraComponent>(
						this,
						TEXT("BulletNiagaraTrail"));
					NiagaraTrailComponent->SetupAttachment(RootComponent);
					NiagaraTrailComponent->RegisterComponent();
				}
				NiagaraTrailComponent->SetAsset(NiagaraSystem);
				NiagaraTrailComponent->Activate(true);
			}));
	}

    const FSoftObjectPath NiagaraCorePath = BulletData.NiagaraCoreSystem.ToSoftObjectPath();
	if (!NiagaraCorePath.IsNull())
	{
		UAssetManager::GetStreamableManager().RequestAsyncLoad(
			NiagaraCorePath,
			FStreamableDelegate::CreateWeakLambda(this, [this, BulletData]() {
				UNiagaraSystem* NiagaraSystem = BulletData.NiagaraCoreSystem.Get();
				if (!NiagaraSystem)
				{
					return;
				}
				if (!NiagaraCoreComponent)
				{
					NiagaraCoreComponent = NewObject<UNiagaraComponent>(
						this,
						TEXT("BulletNiagaraCore"));
					NiagaraCoreComponent->SetupAttachment(RootComponent);
					NiagaraCoreComponent->RegisterComponent();
				}
				NiagaraCoreComponent->SetAsset(NiagaraSystem);
				NiagaraCoreComponent->Activate(true);
			}));
	}

	RegisterBulletComponents(BulletData);

	if (TargetComponent)
	{
		if (BulletData.bIsHoming)
		{
			ProjectileMovementComponent->HomingTargetComponent = TargetComponent;
		}

		OnBulletTargetSet.Broadcast(TargetComponent);
	}
}

void ABsBullet::SetBulletTarget(USceneComponent* TargetComponent)
{
	if (ProjectileMovementComponent->bIsHomingProjectile)
	{
		ProjectileMovementComponent->HomingTargetComponent = TargetComponent;
	}

	OnBulletTargetSet.Broadcast(TargetComponent);
}

void ABsBullet::RegisterCollisionComponents(const FCollisionData& CollisionData)
{
	if (CollisionData.CollisionType == ECollisionType::None)
	{
		if (!GetRootComponent())
		{
			USceneComponent* SceneRoot = NewObject<USceneComponent>(this, TEXT("BulletRoot"));
			SetRootComponent(SceneRoot);
			SceneRoot->RegisterComponent();
		}
		ProjectileMovementComponent->SetUpdatedComponent(GetRootComponent());
		return;
	}

	if (CollisionData.CollisionType == ECollisionType::Box)
	{
		UBoxComponent* BoxComponent = NewObject<UBoxComponent>(this, UBoxComponent::StaticClass(), TEXT("BoxCollision"));
		BoxComponent->SetBoxExtent(CollisionData.BoxSize);
		ShapeComponent = BoxComponent;
	}

	if (CollisionData.CollisionType == ECollisionType::Sphere)
	{
		USphereComponent* SphereComponent = NewObject<USphereComponent>(this, USphereComponent::StaticClass(), TEXT("BoxCollision"));
		SphereComponent->SetSphereRadius(CollisionData.SphereRadius);
		ShapeComponent = SphereComponent;
	}

	if (CollisionData.CollisionType == ECollisionType::Capsule)
	{
		UCapsuleComponent* CapsuleComponent = NewObject<UCapsuleComponent>(this, UCapsuleComponent::StaticClass(), TEXT("BoxCollision"));
		CapsuleComponent->SetCapsuleSize(CollisionData.CapsuleRadius, CollisionData.CapsuleHalfHeight);
		ShapeComponent = CapsuleComponent;
	}

	ShapeComponent->RegisterComponent();

	SetRootComponent(ShapeComponent);
	ProjectileMovementComponent->SetUpdatedComponent(ShapeComponent);
}

void ABsBullet::RegisterBulletComponents(const FBsBulletData& BulletData)
{

	for (int32 ComponentIndex = 0; ComponentIndex < BulletData.BulletComponents.Num(); ++ComponentIndex)
	{
		const FBSComponentData&				   ComponentData = BulletData.BulletComponents[ComponentIndex];
		const TSubclassOf<UBSBulletComponent>& ComponentClass = ComponentData.BulletComponentClass;
		const FInstancedStruct&				   ComponentConfig = ComponentData.BulletComponentConfig;
		if (!ComponentClass || !ComponentConfig.IsValid())
		{
			continue;
		}

		UBSBulletComponent* BulletComponent = NewObject<UBSBulletComponent>(this, ComponentClass);
		BulletComponent->RegisterComponent();
		BulletComponent->InitComponent(ComponentConfig, BulletData);
		OnBulletTargetSet.AddUObject(BulletComponent, &UBSBulletComponent::OnBulletTargetSet);
	}
}

void ABsBullet::UpdateSpeed(const float SpeedScale)
{
	ProjectileMovementComponent->Velocity = ProjectileMovementComponent->Velocity.GetSafeNormal() * ProjectileMovementComponent->MaxSpeed * SpeedScale;
}

void ABsBullet::UpdateHoming(const float HomingPrecisionScale)
{
	ProjectileMovementComponent->HomingAccelerationMagnitude = HomingPrecisionScale;
}
