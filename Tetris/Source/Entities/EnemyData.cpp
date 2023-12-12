#include "EnemyData.h"
#include "../Components/Identification.h"
#include "../Components/visuals.h"
#include "../Components/Physics.h"
#include "../Entities/Prefabs.h"
#include "../Components/Gameplay.h"

bool ESG::EnemyData::Load(	std::shared_ptr<flecs::world> _game,
							std::weak_ptr<const GameConfig> _gameConfig,
							GW::AUDIO::GAudio _audioEngine)
{
	// Grab init settings for players
	std::shared_ptr<const GameConfig> readCfg = _gameConfig.lock();
	
	// add prefab to ECS
	auto blockPrefab = _game->prefab()
		// .set<> in a prefab means components are shared (instanced)
		.set<Orientation>({  })
		.set<Name>({ "Block" })
		// .override<> ensures a component is unique to each entity created from a prefab
		.set_override<Coordinate>({ 0, 0 })
		.override<Position>();

	// register this prefab by name so other systems can use it

	auto wallPrefab = _game->prefab()
		// .set<> in a prefab means components are shared (instanced)
		.set<Name>({ "Wall" })
		// .override<> ensures a component is unique to each entity created from a prefab
		.set_override<Coordinate>({ 0, 0 })
		.override<Position>();

	auto bgPrefab = _game->prefab()
		// .set<> in a prefab means components are shared (instanced)
		.set<Name>({ "BG" })
		// .override<> ensures a component is unique to each entity created from a prefab
		.override<Position>();

	auto dummyBlockPrefab = _game->prefab()
		.set<Name>({ "DummyBlock" })
		.override<DummyBlock>()
		.override<Velocity>()
		.override<Orientation>()
		.override<Position>()
		.override<Torque>()
		.override<Material>();
		//.set_override<Texture>({L""});

	auto dummyTNTPrefab = _game->prefab()
		.set<Name>({ "DummyTNT" })
		.override<DummyBlock>()
		.override<Velocity>()
		.override<Orientation>()
		.override<Position>()
		.override<Torque>()
		.override<Material>();
		//.set_override<Texture>({ L"../Texture/tnt.dds" });

	RegisterPrefab("Block", blockPrefab);
	RegisterPrefab("Wall", wallPrefab);
	RegisterPrefab("BG", bgPrefab);
	RegisterPrefab("DummyBlock", dummyBlockPrefab);
	RegisterPrefab("DummyTNT", dummyTNTPrefab);

	return true;
}

bool ESG::EnemyData::Unload(std::shared_ptr<flecs::world> _game)
{
	// remove all bullets and their prefabs
	_game->defer_begin(); // required when removing while iterating!
	_game->each([](flecs::entity e, Enemy&) {
		e.destruct(); // destroy this entitiy (happens at frame end)
	});
	_game->defer_end(); // required when removing while iterating!

	return true;
}
