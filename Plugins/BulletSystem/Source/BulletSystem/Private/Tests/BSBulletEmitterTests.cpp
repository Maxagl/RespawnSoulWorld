// Zhaobang Liu All Rights Reserved

#if WITH_DEV_AUTOMATION_TESTS

#include "BCBlueprintFunctionLibrary.h"
#include "BSBulletComponent_Emitter.h"
#include "BsBullet.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/WorldSettings.h"
#include "Misc/AutomationTest.h"
#include "Tests/AutomationCommon.h"
#include "UObject/StrongObjectPtr.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBSBulletEmitterScaleTest,
	"BulletSystem.Emitter.ChildTransformAndComponents",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FBSBulletEmitterScaleTest::RunTest(const FString& Parameters)
{
	FTestWorldWrapper TestWorld;
	if (!TestWorld.CreateTestWorld(EWorldType::Game))
	{
		TestWorld.ForwardErrorMessages(this);
		return false;
	}
	UWorld* World = TestWorld.GetTestWorld();
	World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
	if (!TestWorld.BeginPlayInTestWorld())
	{
		TestWorld.ForwardErrorMessages(this);
		return false;
	}

	// Preload the asset, then exercise the normal deferred mesh-load callback.
	TStrongObjectPtr<UStaticMesh> Mesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")));
	if (!TestNotNull(TEXT("Test mesh loads"), Mesh.Get()))
	{
		return false;
	}

	FBsBulletData ChildData;
	ChildData.LocalTransform = FTransform(FRotator::ZeroRotator, FVector(20, 0, 0), FVector(0.01));
	ChildData.Collision.CollisionType = ECollisionType::Box;
	ChildData.Collision.BoxSize = FVector(100);
	ChildData.BulletMesh = Mesh.Get();
	TStrongObjectPtr<UDataTable> Table(NewObject<UDataTable>());
	Table->RowStruct = FBsBulletData::StaticStruct();
	Table->AddRow(TEXT("Child"), ChildData);

	FBSEmitterComponentConfig EmitterConfig;
	for (const float Delay : {0.05f, 0.15f, 0.5f})
	{
		FBSDelayedSpawnEntry& Entry = EmitterConfig.SpawnEntries.AddDefaulted_GetRef();
		Entry.Delay = Delay;
		Entry.BulletData.DataTable = Table.Get();
		Entry.BulletData.RowName = TEXT("Child");
	}
	FBsBulletData ParentData;
	ParentData.LocalTransform = FTransform(FQuat::Identity, FVector::ZeroVector, FVector(0.1));
	FBSComponentData& Emitter = ParentData.BulletComponents.AddDefaulted_GetRef();
	Emitter.BulletComponentClass = UBSBulletComponent_Emitter::StaticClass();
	Emitter.BulletComponentConfig.InitializeAs<FBSEmitterComponentConfig>(EmitterConfig);
	ABsBullet* Parent = UBSBlueprintFunctionLibrary::SpawnBullet(World, ABsBullet::StaticClass(),
		FTransform(FRotator(0, 90, 0), FVector(100, 200, 300)), ParentData,
		FVector::ForwardVector, nullptr, nullptr, nullptr);
	if (!TestNotNull(TEXT("Parent spawns"), Parent))
	{
		return false;
	}
	TestNotNull(TEXT("Empty parent has a root"), Parent->GetRootComponent());

	auto GetChildren = [World, Parent]()
	{
		TArray<ABsBullet*> Children;
		for (TActorIterator<ABsBullet> It(World); It; ++It)
		{
			if (*It != Parent)
			{
				Children.Add(*It);
			}
		}
		return Children;
	};
	auto Advance = [&TestWorld](int32 Frames)
	{
		for (int32 Index = 0; Index < Frames; ++Index)
		{
			TestWorld.TickTestWorld(0.01f);
		}
	};

	TestEqual(TEXT("No child before delay"), GetChildren().Num(), 0);
	Advance(8);
	TArray<ABsBullet*> Children = GetChildren();
	if (!TestEqual(TEXT("First array entry fires once"), Children.Num(), 1))
	{
		return false;
	}
	ABsBullet* FirstChild = Children[0];
	TestTrue(TEXT("Child keeps its own scale instead of multiplying parent scale"),
		FirstChild->GetActorScale3D().Equals(FVector(0.01)));
	TestTrue(TEXT("Child offset uses parent rotation without parent scale"),
		FirstChild->GetActorLocation().Equals(FVector(100, 220, 300), 0.01));
	UBoxComponent* Collision = FirstChild->FindComponentByClass<UBoxComponent>();
	if (TestNotNull(TEXT("Child collision is created"), Collision))
	{
		TestTrue(TEXT("Child collision is registered"), Collision->IsRegistered());
		TestTrue(TEXT("Child collision has the configured world size"), Collision->GetScaledBoxExtent().Equals(FVector(1)));
	}
	UStaticMeshComponent* MeshComponent = FirstChild->FindComponentByClass<UStaticMeshComponent>();
	if (TestNotNull(TEXT("Child mesh is created"), MeshComponent))
	{
		TestTrue(TEXT("Child mesh is registered and visible"), MeshComponent->IsRegistered() && MeshComponent->IsVisible() && !MeshComponent->bHiddenInGame);
		TestTrue(TEXT("Child mesh asset is assigned"), MeshComponent->GetStaticMesh() == Mesh.Get());
		TestEqual(TEXT("Child mesh follows its own root"), MeshComponent->GetAttachParent(), FirstChild->GetRootComponent());
	}

	Parent->SetActorLocation(FVector(400, 500, 600));
	Advance(10);
	Children = GetChildren();
	TestEqual(TEXT("Second array entry fires"), Children.Num(), 2);
	for (ABsBullet* Child : Children)
	{
		if (Child != FirstChild)
		{
			TestTrue(TEXT("Delayed spawn uses current parent location"), Child->GetActorLocation().Equals(FVector(400, 520, 600), 0.01));
		}
	}
	Parent->Destroy();
	Advance(50);
	TestEqual(TEXT("Destroying parent cancels the remaining entry"), GetChildren().Num(), 2);
	TestWorld.ForwardErrorMessages(this);
	return true;
}

#endif
