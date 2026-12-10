// GSND 6250 - Final Project (Long Dusk)

#include "LDCharacter.h"
#include "Engine/DamageEvents.h"
#include "GP3HealthComponent.h"

ALDCharacter::ALDCharacter()
{
	// CombatEnemy only damages actors with this tag
	Tags.AddUnique(FName("Player"));
}

void ALDCharacter::ApplyDamage(float Damage, AActor* DamageCauser, const FVector& DamageLocation, const FVector& DamageImpulse)
{
	// route through TakeDamage so the GP3 health pool and death/restart flow handle it
	TakeDamage(Damage, FDamageEvent(), nullptr, DamageCauser);

	if (MeleeKnockbackScale > 0.0f)
	{
		LaunchCharacter(DamageImpulse * MeleeKnockbackScale, true, true);
	}

	OnMeleeHit(Damage, DamageCauser, DamageLocation);
}

void ALDCharacter::HandleDeath()
{
	// the interface's death call: drain whatever health is left, which fires the normal GP3 death flow
	TakeDamage(TNumericLimits<float>::Max(), FDamageEvent(), nullptr, nullptr);
}

void ALDCharacter::ApplyHealing(float Healing, AActor* Healer)
{
	// called from Blueprint (e.g. BP_LD_HealthPickup) through the CombatDamageable interface
	if (UGP3HealthComponent* HealthComp = FindComponentByClass<UGP3HealthComponent>())
	{
		HealthComp->AddHealth(Healing);
	}
}
