// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Blaster/HUD/BlasterHUD.h"
#include "Blaster/Weapon/WeaponTypes.h"
#include "Blaster/BlasterTypes/CombatState.h"
#include "CombatComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BLASTER_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCombatComponent();
	friend class ABlasterCharacter;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


	//进行装备武器逻辑，处理武器状态、挂接到手上、关闭拾取UI
	void EquipWeapon(class AWeapon* WeaponToEquip);
	void SwapWeapons();

	void Reload();

	UFUNCTION(BlueprintCallable)
	void FinishReloading();

	void FireButtonPressed(bool bPressed);

	UFUNCTION(BlueprintCallable)
	void ShotgunShellReload();

	void JumpToShotgunEnd();

	UFUNCTION(BlueprintCallable)
	void ThrowGrenadeFinished();

	UFUNCTION(BlueprintCallable)
	void LaunchGrenade();

	UFUNCTION(Server , Reliable)
	void ServerLaunchGrenade(const FVector_NetQuantize& Target);

	void PickupAmmo(EWeaponType WeaponType, int32 AmmoAmount); 
protected:
	virtual void BeginPlay() override;

	void SetAiming(bool bIsAiming);

	//不管是客户端还是服务端调用这个函数，都是让服务端的实例去执行这个函数
	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bIsAiming);

	UFUNCTION()
	void OnRep_EquippedWeapon();

	UFUNCTION()
	void OnRep_SecondaryWeapon();

	void Fire();
	
	UFUNCTION(Server,Reliable)
	void ServerFire(const FVector_NetQuantize& TraceHitTarget);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastFire(const FVector_NetQuantize& TraceHitTarget);

	void TraceUnderCrosshairs(FHitResult& TraceHitResult);

	void SetHUDCrosshairs(float DeltaTime);

	UFUNCTION(Server ,Reliable)
	void ServerReload();

	void HandleReload();
	int32 AmountToReload();

	void ThrowGrenade();

	UFUNCTION(Server,Reliable)
	void ServerThrowGrenade();

	UPROPERTY(EditAnywhere)
	TSubclassOf<class AProjectile> GrenadeClass;

	void DropEquippedWeapon();
	void AttachActorToRightHand(AActor* ActorToAttach);
	void AttachActorToLeftHand(AActor* ActorToAttach);
	void AttachActorToBackpack(AActor* ActorToAttach);
	void UpdateCarriedAmmo();
	void PlayEquipWeaponSound(AWeapon* WeaponToEquip);
	void ReloadEmptyWeapon();
	void ShowAttachedGrenade(bool bShowGrenade);
	void EquipPrimaryWeapon(AWeapon* WeaponToEquip);
	void EquipSecondaryWeapon(AWeapon* WeaponToEquip);

private:
	UPROPERTY()
	class ABlasterCharacter* Character;
	UPROPERTY()
	class ABlasterPlayerController* Controller;
	UPROPERTY()
	class ABlasterHUD* HUD;

	UPROPERTY(ReplicatedUsing = OnRep_EquippedWeapon)
	 AWeapon* EquippedWeapon;

	UPROPERTY(ReplicatedUsing = OnRep_SecondaryWeapon)
	 AWeapon* SecondaryWeapon;

	 UPROPERTY(Replicated)
	 bool bAiming;

	 UPROPERTY(EditAnywhere)
	 float BaseWalkSpeed;

	 UPROPERTY(EditAnywhere)
	 float AimWalkSpeed;

	 bool bFireButtonPressed;

	 float CrosshairVelocityFactor;
	 float CrosshairInAirFactor;
	 float CrosshairAimFactor;
	 float CrosshairShootingFactor;

	 FVector HitTarget;
	 FHUDPackage HUDpackage;


	 float DefaultFOV; //未瞄准的，是相机的基础视野或在开始播放时的初始视野
	 float CurrentFOV;

	 UPROPERTY(EditAnywhere , Category = Combat)
	 float ZoomedFOV = 30.f;

	 UPROPERTY(EditAnywhere, Category = Combat)
	 float ZoomInterpSpeed = 20.f;

	 void InterpFOV(float DeltaTime);

	 /**
	 * 自动射击
	 */
	 FTimerHandle FireTimer;

	 bool bCanFire = true;

	 void StartFireTimer();
	 void FireTimerFinished();

	 bool CanFire();

	 //当前装备武器的携带弹药
	 UPROPERTY(ReplicatedUsing = OnRep_CarriedAmmo)
	 int32 CarriedAmmo;

	 UFUNCTION()
	 void OnRep_CarriedAmmo();

	 TMap<EWeaponType, int32> CarriedAmmoMap; //哈希数在服务器和客户端算出来的索引可能不一样

	 UPROPERTY(EditAnywhere)
	 int32 MaxCarriedAmmo = 500; 

	 UPROPERTY(EditAnywhere)
	 int32 StartingARAmmo = 30;

	 UPROPERTY(EditAnywhere)
	 int32 StartingRocketAmmo = 0;

	 UPROPERTY(EditAnywhere)
	 int32 StartingPistolAmmo = 0;

	 UPROPERTY(EditAnywhere)
	 int32 StartingSMGAmmo = 0;

	 UPROPERTY(EditAnywhere)
	 int32 StartingShotgunAmmo = 0;

	 UPROPERTY(EditAnywhere)
	 int32 StartingSniperAmmo = 0;
	
	 UPROPERTY(EditAnywhere)
	 int32 StartingGrenadeLauncherAmmo = 0;

	 void InitializeCarriedAmmo();

	 UPROPERTY(ReplicatedUsing = OnRep_CombatState)
	 ECombatState CombatState = ECombatState::ECS_Unoccupied;

	 UFUNCTION()
	 void OnRep_CombatState();

	 void UpdateAmmoValues();
	 void UpdateShotgunAmmoValues();
	  
	 UPROPERTY(ReplicatedUsing = OnRep_Grenades)
	 int32 Grenades = 4;

	 UFUNCTION()
	 void OnRep_Grenades();

	 UPROPERTY(EditAnywhere)
	 int32 MaxGrenades = 4;


	 void UpdateHUDGrenades();

	 
public:	
	FORCEINLINE int32 GetGrenades() const { return Grenades; }
	bool ShouldSwapWeapons();
};
