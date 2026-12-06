// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileWeapon.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Projectile.h"


/**
 * @brief 发射子弹函数，服务端权威执行，生成投射物子弹Actor
 * @param HitTarget 准星射线检测得到的命中目标世界坐标
 * 逻辑：拿到枪口Socket位置，计算枪口指向目标的旋转，在枪口位置生成子弹投射物，设置Owner和Instigator用于伤害判定
 * 仅服务端执行（HasAuthority校验），客户端不会生成子弹
 */
void AProjectileWeapon::Fire(const FVector& HitTarget)
{
	Super::Fire(HitTarget);

	if (!HasAuthority()) return;

	APawn* InstigatorPawn = Cast<APawn>(GetOwner());
	const USkeletalMeshSocket* MuzzleFlash = GetWeaponMesh()->GetSocketByName(FName("MuzzleFlash"));
	if (MuzzleFlash )
	{
		FTransform SocketTransform = MuzzleFlash->GetSocketTransform(GetWeaponMesh());
		//求出从枪口位置到目标位置的向量
		FVector ToTarget = HitTarget - SocketTransform.GetLocation();
		FRotator TargetRotation = ToTarget.Rotation();

		if (ProjectileClass && InstigatorPawn)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = GetOwner();
			SpawnParams.Instigator = InstigatorPawn;

			UWorld* World = GetWorld();
			if (World)
			{
				World->SpawnActor<AProjectile>(
					ProjectileClass,
					SocketTransform.GetLocation(),
					TargetRotation,
					SpawnParams
					);
			}
		}
		
	}
}
