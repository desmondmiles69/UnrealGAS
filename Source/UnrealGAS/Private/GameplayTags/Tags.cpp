#include "GameplayTags/Tags.h"

namespace Tags
{
	namespace SetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile, "Tags.SetByCaller.Projectile", "Tag by set by caller magnitude for projectiles")
	}
	namespace AbilityTags
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary, "Tags.AbilityTags.Primary", "Tag for primary ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "Tags.AbilityTags.Secondary", "Tag for secondary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "Tags.AbilityTags.Tertiary", "Tag for Tertiary Ability");

		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven, "Tags.Abilities.ActivateOnGiven", "Tag for on activating on giv en abilities");

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "Tags.AbilityTags.Enemy.Attack", "Tag for Enemy Attack");
		}
	}

	namespace Events
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(KillScored, "Tags.Events.KillScored", "Tag for the KillScoredEvent");
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "Tags.Events.Enemy.HitReact", "Tag for enemy hit react event");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndAttack, "Tags.Events.Enemy.EndAttack", "Tag for when enemy finishes attacking")
		}
	}
}