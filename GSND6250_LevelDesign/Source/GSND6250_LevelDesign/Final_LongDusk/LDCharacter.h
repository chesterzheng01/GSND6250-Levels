// GSND 6250 - Final Project (Long Dusk)

#pragma once

#include "CoreMinimal.h"
#include "GP3Character.h"
#include "CombatDamageable.h"
#include "LDCharacter.generated.h"

/**
 *  Player character for the final project.
 *  Same gun and health as GP3. The only addition is the CombatDamageable interface,
 *  which the Variant_Combat melee enemies need to hurt the player. That interface is
 *  NotBlueprintable, so it has to live in C++; everything else goes in Blueprint.
 */
UCLASS(abstract)
class ALDCharacter : public AGP3Character, public ICombatDamageable
{
	GENERATED_BODY()

protected:

	/** Scales the knockback the melee enemies send. 0 turns knockback off */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Health", meta = (ClampMin = 0))
	float MeleeKnockbackScale = 1.0f;

public:

	ALDCharacter();

	// ~begin ICombatDamageable
	virtual void ApplyDamage(float Damage, AActor* DamageCauser, const FVector& DamageLocation, const FVector& DamageImpulse) override;
	virtual void HandleDeath() override;
	virtual void ApplyHealing(float Healing, AActor* Healer) override;
	// ~end ICombatDamageable

protected:

	/** Called when a melee enemy hits us, after the damage is applied. Use for hit flash, sound and camera shake */
	UFUNCTION(BlueprintImplementableEvent, Category="Health")
	void OnMeleeHit(float Damage, AActor* DamageCauser, const FVector& DamageLocation);
};
