/*
ALLY_WEAPON_SWAP.C

Halo 2's weapon swap with an ally, in the campaign (game.ally_weapon_swap,
on by default; network_standard_ally_weapon_swap). A player on foot beside
an armed ally (an AI on the player's side: game_team_is_ally, a marine, the
crew, Sergeant Johnson, whoever the level's scripts make one), facing it, is
offered "Hold <action> to swap weapons" (hud.c), and the hold that swaps a
weapon on the ground (player_control.c's minimum_weapon_swap_ticks, so a tap
never does it) trades the weapons in their hands: the player takes the
ally's, rounds and all, and the ally the player's.

Neither weapon may be one that does not count toward the two (a flag, a
ball, a bomb) or one that cannot be fired (an empty one, which a drop
deletes), and the two must differ; an unarmed ally, one riding or driving,
or a player in a vehicle is offered none. As a weapon on the ground is,
the swap is the host's to decide (players.c's players_decide_pickups): its
weapons and inventories reach the clients as a pickup's do.
*/

#include "cseries.h"
#include "cseries/errors.h"
#include "game/game.h"
#include "game/game_allegiance.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "items/weapons.h"
#include "items/weapon_definitions.h"
#include "objects/objects.h"
#include "units/units.h"
#include "tag_files/tag_groups.h"
#include "cache/cache_files.h"
#include "network_standard.h"
#include "ally_weapon_swap.h"

#include <string.h>

void platform_log(const char *format, ...);

/* ---------- constants */

/* how squarely the player faces the ally: the cosine of the most the
direction to it may be off the way they look (60 degrees) */
#define ALLY_WEAPON_SWAP_FACING 0.5f

/* ---------- private code */

static long ally_weapon_swap_weapon_in_hand(
	struct unit_datum const *unit,
	long unit_index)
{
	if (unit->unit.current_weapon_index < 0 || unit->unit.current_weapon_index >= MAXIMUM_WEAPONS_PER_UNIT)
		return NONE;
	return unit_inventory_get_weapon(unit_index, unit->unit.current_weapon_index);
}

/* a weapon that may change hands: one that counts toward the two and can be
fired */
static boolean ally_weapon_swap_tradeable(
	long weapon_index)
{
	struct weapon_datum *weapon;

	if (weapon_index == NONE)
		return FALSE;
	weapon = weapon_get(weapon_index);
	if (TEST_FLAG(weapon_definition_get(weapon->definition_index)->weapon.flags,
		_weapon_doesnt_count_toward_maximum_bit))
	{
		return FALSE;
	}
	return weapon_can_be_fired(weapon_index);
}

/* ---------- public code */

boolean ally_weapon_swap_offered(
	long player_index,
	long unit_index)
{
	struct player_datum *player = player_get(player_index);
	struct unit_datum *unit;
	struct unit_datum *ally;
	long given, taken;
	real_vector3d toward;
	real distance;

	if (!network_standard_ally_weapon_swap() || game_engine_running() || player->unit_index == NONE ||
		unit_index == NONE || unit_index == player->unit_index)
	{
		return FALSE;
	}
	unit = unit_get(player->unit_index);
	ally = unit_get(unit_index);
	if (ally->object.type != _object_type_biped || TEST_FLAG(ally->object.damage_flags, _object_dead_bit) ||
		TEST_FLAG(unit->object.damage_flags, _object_dead_bit) || ally->unit.player_index != NONE ||
		ally->unit.actor_index == NONE || ally->object.parent_object_index != NONE ||
		unit->object.parent_object_index != NONE ||
		!game_team_is_ally(unit->object.owner_team_index, ally->object.owner_team_index))
	{
		return FALSE;
	}
	given = ally_weapon_swap_weapon_in_hand(unit, player->unit_index);
	taken = ally_weapon_swap_weapon_in_hand(ally, unit_index);
	if (!ally_weapon_swap_tradeable(given) || !ally_weapon_swap_tradeable(taken) ||
		weapon_get(given)->definition_index == weapon_get(taken)->definition_index)
	{
		return FALSE;
	}
	/* (facing it) */
	vector_from_points3d(&unit->object.bounding_sphere_center, &ally->object.bounding_sphere_center, &toward);
	distance = magnitude3d(&toward);
	if (distance < 1e-4f)
		return TRUE;
	return dot_product3d(&toward, &unit->unit.looking_vector) >= ALLY_WEAPON_SWAP_FACING * distance;
}

long ally_weapon_swap_held(
	long player_index,
	long unit_index)
{
	struct player_datum *player = player_get(player_index);
	long given, taken;

	if (!ally_weapon_swap_offered(player_index, unit_index))
	{
		error(_error_log, "ally weapon swap: player %lx: ally %lx no longer offered", player_index, unit_index);
		return NONE;
	}
	given = ally_weapon_swap_weapon_in_hand(unit_get(player->unit_index), player->unit_index);
	taken = ally_weapon_swap_weapon_in_hand(unit_get(unit_index), unit_index);
	/* (the ally lets go of its weapon, then the player of theirs; each takes
	the other's. A player whose weapon will not leave their hands gets the
	ally's back to it) */
	if (!unit_drop_current_weapon(unit_index, TRUE))
	{
		error(_error_log, "ally weapon swap: ally %lx would not let go of weapon %lx", unit_index, taken);
		return NONE;
	}
	if (!unit_drop_selected_weapon(player->unit_index))
	{
		error(_error_log, "ally weapon swap: player %lx would not let go of weapon %lx", player_index, given);
		unit_add_weapon_to_inventory(unit_index, taken, TRUE);
		return NONE;
	}
	if (!object_try_and_get(taken) || !unit_add_weapon_to_inventory(player->unit_index, taken, TRUE))
		error(_error_log, "ally weapon swap: player %lx could not take weapon %lx", player_index, taken);
	if (!object_try_and_get(given) || !unit_add_weapon_to_inventory(unit_index, given, TRUE))
		error(_error_log, "ally weapon swap: ally %lx could not take weapon %lx", unit_index, given);
	error(_error_log, "ally weapon swap: player %lx's unit %lx takes weapon %lx from ally %lx, which takes weapon %lx",
		player_index, player->unit_index, taken, unit_index, given);
	return taken;
}

/* (the test's) a weapon whose tag's name has the text in it, made and put
in the player's hands in place of every other */
static void ally_weapon_swap_test_give(
	long unit_index,
	char const *name)
{
	struct tag_iterator iterator;
	long tag_index;

	tag_iterator_new(&iterator, WEAPON_DEFINITION_TAG);
	while ((tag_index = tag_iterator_next(&iterator)) != NONE)
	{
		struct object_placement_data placement;
		long weapon_index;

		if (!strstr(tag_get_name(tag_index), name))
			continue;
		object_placement_data_new(&placement, tag_index, NONE);
		weapon_index = object_new(&placement);
		if (weapon_index != NONE && !unit_add_weapon_to_inventory(unit_index, weapon_index, _unit_add_weapon_replace))
			object_delete(weapon_index);
		platform_log("ally weapon swap test: the player given %s (%08lx)", tag_get_name(tag_index),
			(unsigned long)weapon_index);
		return;
	}
	platform_log("ally weapon swap test: no weapon '%s' on this map", name);
}

/* (the test's) a unit's weapon in hand, its rounds, and its others */
static void ally_weapon_swap_test_log_weapons(
	char const *who,
	long unit_index)
{
	struct unit_datum *unit = unit_get(unit_index);
	long weapon_index = ally_weapon_swap_weapon_in_hand(unit, unit_index);
	short slot;

	if (weapon_index == NONE)
	{
		platform_log("ally weapon swap check: %s %08lx holds nothing", who, (unsigned long)unit_index);
	}
	else
	{
		struct weapon_datum *weapon = weapon_get(weapon_index);

		platform_log("ally weapon swap check: %s %08lx holds %s (%08lx), %d loaded, %d more, fired at tick %ld",
			who, (unsigned long)unit_index, tag_get_name(weapon->definition_index), (unsigned long)weapon_index,
			(int)weapon->weapon.magazines[0].rounds_loaded, (int)weapon->weapon.magazines[0].rounds_total,
			(long)weapon->weapon.game_time_last_fired);
	}
	for (slot = 0; slot < MAXIMUM_WEAPONS_PER_UNIT; slot++)
	{
		long other = unit->unit.weapon_object_indices[slot];

		if (other != NONE && other != weapon_index)
		{
			platform_log("ally weapon swap check: %s %08lx carries %s (%08lx) too", who, (unsigned long)unit_index,
				tag_get_name(weapon_get(other)->definition_index), (unsigned long)other);
		}
	}
}

static long ally_weapon_swap_test_ally = NONE;

boolean ally_weapon_swap_test(
	char const *arguments)
{
	long player_index = local_player_get_player_index(0);
	struct player_datum *player = player_index != NONE ? player_get(player_index) : NULL;
	struct unit_datum *unit;
	struct object_iterator iterator;
	struct unit_datum *ally;
	long nearest = NONE;
	real nearest_distance = 1e9f;
	real_vector3d toward;
	real_point3d position;
	real distance;

	if (game_connection() != _game_connection_local || !player || player->unit_index == NONE)
	{
		platform_log("ally weapon swap test: a game of this computer's, its first player alive");
		return TRUE;
	}
	unit = unit_get(player->unit_index);
	while (arguments && (*arguments == ' ' || *arguments == '\t'))
		arguments++;
	/* ("give <name>": the player's weapons one, made from the weapon tag
	whose name has the text in it) */
	if (arguments && strncmp(arguments, "give ", 5) == 0)
	{
		ally_weapon_swap_test_give(player->unit_index, arguments + 5);
		return TRUE;
	}
	if (arguments && (strstr(arguments, "check") || strstr(arguments, "swap")) &&
		(ally_weapon_swap_test_ally == NONE || !object_try_and_get(ally_weapon_swap_test_ally)))
	{
		platform_log("ally weapon swap check: no ally placed");
		return TRUE;
	}
	/* ("swap": the action button held out on the placed ally, as the
	host's players.c has it) */
	if (arguments && strstr(arguments, "swap"))
	{
		platform_log("ally weapon swap test: swapped, the player taking %08lx",
			(unsigned long)ally_weapon_swap_held(player_index, ally_weapon_swap_test_ally));
		return TRUE;
	}
	/* ("check": what the player is offered, and why the ally is or is not;
	what each holds) */
	if (arguments && strstr(arguments, "check"))
	{
		ally_weapon_swap_test_log_weapons("player", player->unit_index);
		ally_weapon_swap_test_log_weapons("ally", ally_weapon_swap_test_ally);
		ally = unit_get(ally_weapon_swap_test_ally);
		vector_from_points3d(&unit->object.bounding_sphere_center, &ally->object.bounding_sphere_center, &toward);
		distance = magnitude3d(&toward);
		platform_log("ally weapon swap check: action %d on %08lx; ally %08lx %.2f away (spheres %.2f + %.2f), facing %.2f, "
			"offered %d, in hand %s, the ally's %s",
			(int)player->action_result, (unsigned long)player->action_object_index,
			(unsigned long)ally_weapon_swap_test_ally, (double)distance, (double)unit->object.bounding_sphere_radius,
			(double)ally->object.bounding_sphere_radius,
			distance > 1e-4f ? (double)(dot_product3d(&toward, &unit->unit.looking_vector) / distance) : 1.0,
			(int)ally_weapon_swap_offered(player_index, ally_weapon_swap_test_ally),
			ally_weapon_swap_weapon_in_hand(unit, player->unit_index) != NONE ?
			tag_get_name(weapon_get(ally_weapon_swap_weapon_in_hand(unit, player->unit_index))->definition_index) : "none",
			ally_weapon_swap_weapon_in_hand(ally, ally_weapon_swap_test_ally) != NONE ?
			tag_get_name(weapon_get(ally_weapon_swap_weapon_in_hand(ally, ally_weapon_swap_test_ally))->definition_index) :
			"none");
		return TRUE;
	}
	object_iterator_new(&iterator, _object_mask_biped, 0);
	while ((ally = (struct unit_datum *)object_iterator_next(&iterator)) != NULL)
	{
		long weapon_index = ally_weapon_swap_weapon_in_hand(ally, iterator.index);

		if (iterator.index == player->unit_index || ally->unit.player_index != NONE || ally->unit.actor_index == NONE ||
			ally->object.parent_object_index != NONE || TEST_FLAG(ally->object.damage_flags, _object_dead_bit) ||
			!game_team_is_ally(unit->object.owner_team_index, ally->object.owner_team_index) ||
			!ally_weapon_swap_tradeable(weapon_index))
		{
			continue;
		}
		distance = distance3d(&unit->object.position, &ally->object.position);
		if (distance < nearest_distance)
		{
			nearest_distance = distance;
			nearest = iterator.index;
		}
	}
	if (nearest == NONE)
	{
		platform_log("ally weapon swap test: no armed ally");
		return TRUE;
	}
	ally = unit_get(nearest);
	ally_weapon_swap_test_ally = nearest;
	/* (half a world unit from it, on the way from the player, facing it) */
	vector_from_points3d(&ally->object.position, &unit->object.position, &toward);
	toward.k = 0.f;
	if (normalize3d(&toward) < 1e-4f)
		toward = *global_forward3d;
	position = ally->object.position;
	position.x += toward.i * 0.5f;
	position.y += toward.j * 0.5f;
	toward.i = -toward.i;
	toward.j = -toward.j;
	object_set_position(player->unit_index, &position, &toward, global_up3d);
	player_control_set_facing(0, &toward);
	platform_log("ally weapon swap test: the player at ally %08lx (%s), %.1f away before; its weapon %s, the player's %s",
		(unsigned long)nearest, tag_get_name(ally->definition_index), (double)nearest_distance,
		tag_get_name(weapon_get(ally_weapon_swap_weapon_in_hand(ally, nearest))->definition_index),
		ally_weapon_swap_weapon_in_hand(unit, player->unit_index) != NONE ?
		tag_get_name(weapon_get(ally_weapon_swap_weapon_in_hand(unit, player->unit_index))->definition_index) : "none");
	return TRUE;
}
