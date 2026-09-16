// Zhaobang Liu All Rights Reserved

#include "BSBulletComponent_Emitter.h"

#include "BCBlueprintFunctionLibrary.h"
#include "BsBullet.h"
#include "Engine/World.h"
#include "StructUtils/InstancedStruct.h"

DEFINE_LOG_CATEGORY_STATIC(LogBulletEmitter, Log, All);

void UBSBulletComponent_Emitter::InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData)
{
	Super::InitComponent(ComponentConfig, BulletData);
	ClearSpawnTimers();
	SpawnEntries.Reset();

	const FBSEmitterComponentConfig* Config = ComponentConfig.GetPtr<FBSEmitterComponentConfig>();
	if (!Config)
	{
		UE_LOG(LogBulletEmitter, Warning, TEXT("%s requires FBSEmitterComponentConfig."), *GetNameSafe(GetOwner()));
		return;
	}

	SpawnEntries = Config->SpawnEntries;
	if (HasBegunPlay())
	{
		StartSpawnTimers();
	}
}

void UBSBulletComponent_Emitter::BeginPlay()
{
	Super::BeginPlay();
	StartSpawnTimers();
}

void UBSBulletComponent_Emitter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearSpawnTimers();
	Super::EndPlay(EndPlayReason);
}

void UBSBulletComponent_Emitter::ClearSpawnTimers()
{
	if (UWorld* World = GetWorld())
	{
		for (FTimerHandle& Handle : SpawnTimers)
		{
			World->GetTimerManager().ClearTimer(Handle);
		}
	}
	SpawnTimers.Reset();
}

void UBSBulletComponent_Emitter::StartSpawnTimers()
{
	ClearSpawnTimers();
	if (!Owner.IsValid() || !GetWorld())
	{
		return;
	}

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	for (int32 Index = 0; Index < SpawnEntries.Num(); ++Index)
	{
		const float Delay = SpawnEntries[Index].Delay;
		if (!FMath::IsFinite(Delay) || Delay < 0.f)
		{
			UE_LOG(LogBulletEmitter, Warning, TEXT("Skipping entry %d on %s: delay must be finite and non-negative."), Index, *GetNameSafe(GetOwner()));
			continue;
		}

		FTimerDelegate Callback = FTimerDelegate::CreateUObject(this, &UBSBulletComponent_Emitter::SpawnEntry, Index);
		FTimerHandle Handle;
		if (Delay == 0.f)
		{
			Handle = TimerManager.SetTimerForNextTick(Callback);
		}
		else
		{
			TimerManager.SetTimer(Handle, Callback, Delay, false);
		}
		SpawnTimers.Add(Handle);
	}
}

void UBSBulletComponent_Emitter::SpawnEntry(int32 EntryIndex)
{
	ABsBullet* ParentBullet = Owner.Get();
	if (!IsValid(ParentBullet) || ParentBullet->IsActorBeingDestroyed() || !SpawnEntries.IsValidIndex(EntryIndex))
	{
		return;
	}

	// Copy before spawning: construction/BeginPlay can invoke gameplay code.
	const FBSDelayedSpawnEntry Entry = SpawnEntries[EntryIndex];
	const FBsBulletData* ChildData = Entry.BulletData.GetRow<FBsBulletData>(TEXT("BulletEmitter"));
	if (!ChildData)
	{
		UE_LOG(LogBulletEmitter, Warning, TEXT("Skipping entry %d on %s: invalid bullet data row."), EntryIndex, *GetNameSafe(ParentBullet));
		return;
	}

	const FBsBulletData ChildDataCopy = *ChildData;
	// A spawned bullet has its own size. Inheriting the emitter's scale would
	// shrink both mesh and collision again at every generation.
	FTransform SpawnTransform = ParentBullet->GetActorTransform();
	SpawnTransform.SetScale3D(FVector::OneVector);
	const FTransform ChildTransform = ChildDataCopy.LocalTransform * SpawnTransform;
	UBSBlueprintFunctionLibrary::SpawnBullet(
		this,
		Entry.BulletClass ? Entry.BulletClass.Get() : ABsBullet::StaticClass(),
		SpawnTransform,
		ChildDataCopy,
		ChildTransform.GetUnitAxis(EAxis::X),
		CurrentTarget.Get(),
		ParentBullet->GetOwner(),
		ParentBullet->GetInstigator());
}
