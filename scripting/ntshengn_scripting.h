#pragma once
#include "../Common/scene_manager/ntshengn_scene_manager_interface.h"
#include "../Common/script/ntshengn_script.h"
#include "../Common/script/ntshengn_script_manager_interface.h"
#include "../command_line/ntshengn_command_line.h"
#include "../ecs/ntshengn_ecs.h"
#include "../asset_manager/ntshengn_asset_manager.h"
#include "../job_system/ntshengn_job_system.h"
#include "../profiler/ntshengn_profiler.h"
#include "../frame_manager/ntshengn_frame_manager.h"
#include "../networking/ntshengn_networking.h"
#include <unordered_map>
#include <set>

namespace NtshEngn {

	class Scripting : public System {
	public:
		void update(float dt);

		void lateUpdate(float dt);

		void onSceneEnter(const std::string& filePath);
		void onSceneExit(const std::string& filePath);

		void setModules(GraphicsModuleInterface* graphicsModule, PhysicsModuleInterface* physicsModule, WindowModuleInterface* windowModule, AudioModuleInterface* audioModule, PlatformModuleInterface* platformModule);
		void setScriptManager(ScriptManagerInterface* scriptManager);
		void setCommandLine(CommandLine* commandLine);
		void setECS(ECS* ecs);
		void setAssetManager(AssetManager* assetManager);
		void setFrameManager(FrameManager* frameManager);
		void setJobSystem(JobSystem* jobSystem);
		void setProfiler(Profiler* profiler);
		void setNetworking(Networking* networking);
		void setSceneManager(SceneManagerInterface* sceneManager);

	public:
		void onEntityComponentAdded(Entity entity, Component componentID);
		void onEntityComponentRemoved(Entity entity, Component componentID);

	private:
		GraphicsModuleInterface* m_graphicsModule = nullptr;
		PhysicsModuleInterface* m_physicsModule = nullptr;
		WindowModuleInterface* m_windowModule = nullptr;
		AudioModuleInterface* m_audioModule = nullptr;
		PlatformModuleInterface* m_platformModule = nullptr;

		CommandLine* m_commandLine = nullptr;

		ECS* m_ecs = nullptr;

		AssetManager* m_assetManager = nullptr;

		FrameManager* m_frameManager = nullptr;

		JobSystem* m_jobSystem = nullptr;

		Profiler* m_profiler = nullptr;

		Networking* m_networking = nullptr;

		SceneManagerInterface* m_sceneManager = nullptr;

	private:
		ScriptManagerInterface* m_scriptManager;
		std::set<Entity> m_entityScripts;
		std::set<Entity> m_entityScriptsToDestroy;
	};

}