// GSND 6250 - Final Project (Long Dusk)

#include "LDCharacter.h"
#include "Engine/DamageEvents.h"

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
	// the GP3 health component has no healing; nothing in the final project heals the player yet
}
