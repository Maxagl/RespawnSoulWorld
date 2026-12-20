// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/RswAIController.h"
#include "Navigation/CrowdFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/RswHeroCharacter.h"
#include "Perception/AIPerceptionSystem.h"

#include "RswDebugHelper.h"

ARswAIController::ARswAIController(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer.SetDefaultSubobjectClass<UCrowdFollowingComponent>("PathFollowingComponent"))
{
	AISenseConfig_Sight = CreateDefaultSubobject<UAISenseConfig_Sight>("EnemySenseConfig_Sight");
	AISenseConfig_Sight->DetectionByAffiliation.bDetectEnemies = true;
	AISenseConfig_Sight->DetectionByAffiliation.bDetectFriendlies = false;
	AISenseConfig_Sight->DetectionByAffiliation.bDetectNeutrals = false;
	AISenseConfig_Sight->SightRadius = 5000.f;
	AISenseConfig_Sight->LoseSightRadius = 0.f;
	AISenseConfig_Sight->PeripheralVisionAngleDegrees = 360.f;
	
	EnemyPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("EnemyPerceptionComponent");
	EnemyPerceptionComponent->ConfigureSense(*AISenseConfig_Sight);
	EnemyPerceptionComponent->SetDominantSense(UAISenseConfig_Sight::StaticClass());
	EnemyPerceptionComponent->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &ThisClass::OnEnemyPerceptionUpdated);

	SetGenericTeamId(FGenericTeamId(1));
}

ETeamAttitude::Type ARswAIController::GetTeamAttitudeTowards(const AActor& Other) const
{
	const APawn* PawnToCheck = Cast<const APawn>(&Other);
	if (!PawnToCheck)
	{
		return ETeamAttitude::Neutral;
	}

	const IGenericTeamAgentInterface* OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(PawnToCheck);
	if (!OtherTeamAgent)
	{
		OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(PawnToCheck->GetController());
	}

	if (OtherTeamAgent && OtherTeamAgent->GetGenericTeamId() < GetGenericTeamId())
	{
		return ETeamAttitude::Hostile;
	}

	return ETeamAttitude::Friendly;
}

void ARswAIController::BeginPlay()
{
	Super::BeginPlay();
	if (UCrowdFollowingComponent* CrowdComp = Cast<UCrowdFollowingComponent>(GetPathFollowingComponent()))
	{
		CrowdComp->SetCrowdSimulationState(bEnableDetourCrowdAvoidance ? ECrowdSimulationState::Enabled : ECrowdSimulationState::Disabled);

		switch (DetourCrowdAvoidanceQuality)
		{
		case 1: CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Low);    break;
		case 2: CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Medium); break;
		case 3: CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Good);   break;
		case 4: CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::High);   break;
		default:
			break;
		}

		CrowdComp->SetAvoidanceGroup(1);
		CrowdComp->SetGroupsToAvoid(1);
		CrowdComp->SetCrowdCollisionQueryRange(CollisionQueryRange);
	}
}

// 第一次进入，和销毁离开的时候都会触发
void ARswAIController::OnEnemyPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		if (!BlackboardComponent->GetValueAsObject(FName("TargetActor")) && Stimulus.WasSuccessfullySensed() && Actor)
		{
			// Debug::Print(FString("Add Target Actor") + Actor->GetName(), FColor::Green);
			BlackboardComponent->SetValueAsObject(FName("TargetActor"), Actor);
		}
		else if(BlackboardComponent->GetValueAsObject(FName("TargetActor")) && !Stimulus.WasSuccessfullySensed() && Actor)
		{
			if (Actor->IsA(ARswHeroCharacter::StaticClass()))
			{
				// Debug::Print(FString("Remove Target Actor") + Actor->GetName(), FColor::Red);
				BlackboardComponent->ClearValue(FName("TargetActor"));
			}
		}
	}
}

void ARswAIController::UpdateAISenseConfig(float SightRadius, float LoseSightRadius, float PeripheralVisionAngleDegrees)
{
	AISenseConfig_Sight->SightRadius = SightRadius;
	AISenseConfig_Sight->LoseSightRadius = LoseSightRadius;
	AISenseConfig_Sight->PeripheralVisionAngleDegrees = PeripheralVisionAngleDegrees;
	EnemyPerceptionComponent->ConfigureSense(*AISenseConfig_Sight);
}

