// Zhaobang Liu All Rights Reserved

#include "BSBulletComponent_Laser.h"

#include "BsBullet.h"
#include "BSComponentStruct.h"
#include "KismetTraceUtils.h"

UBSBulletComponent_Laser::UBSBulletComponent_Laser()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UBSBulletComponent_Laser::InitComponent(const FInstancedStruct& ComponentConfig, const FBsBulletData& BulletData)
{
	Super::InitComponent(ComponentConfig, BulletData);
	LaserLength = ComponentConfig.Get<FBSLaserComponentConfig>().LaserLength;
}

void UBSBulletComponent_Laser::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (Owner.IsValid())
	{
		FHitResult HitResult;
		FCollisionQueryParams CollisionQueryParam;
		CollisionQueryParam.AddIgnoredActor(Owner.Get());
		GetWorld()->LineTraceSingleByChannel(
			HitResult,
			Owner->GetActorLocation(),
			Owner->GetActorLocation() + Owner->GetActorForwardVector() * LaserLength,
			ECC_Visibility,
            CollisionQueryParam);

		DrawDebugLineTraceSingle(GetWorld(), Owner->GetActorLocation(), Owner->GetActorLocation() + Owner->GetActorForwardVector() * LaserLength, EDrawDebugTrace::Type::ForOneFrame, HitResult.bBlockingHit, HitResult, FColor::Green, FColor::Red, 0.f);
	}
}
