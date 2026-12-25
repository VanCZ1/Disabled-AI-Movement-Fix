#include "Hooks.h"

#include <safetyhook.hpp>

namespace Hooks
{
	namespace
	{
		bool ShouldStopMovement(const RE::Actor* a_actor)
		{
			if (a_actor) {
				if (!a_actor->IsAIEnabled() && !a_actor->IsPlayerRef()) {
					return true;
				}
			}

			return false;
		}
	}

	class ActorMoveHook
	{
	public:
		static void Install()
		{
			safetyhook::MidHookFn callback;
			switch (REL::Module::GetRuntime()) {
			case REL::Module::Runtime::SE:
				callback = &ThunkSE;
				break;
			case REL::Module::Runtime::AE:
				callback = &ThunkAE;
				break;
			case REL::Module::Runtime::VR:
				callback = &ThunkVR;
				break;
			default:
				logger::error("Unknown runtime for ActorMoveHook!");
				return;
			}

			REL::Relocation<std::uintptr_t> target{ REL::VariantID(36507, 37507, 0x5ECF20), REL::VariantOffset(0x1A8, 0x18C, 0x19F) };
			hook = safetyhook::create_mid(target.address(), callback);
			if (!hook) {
				logger::error("Failed to hook ActorMove!");
			}
		}

	private:
		static void ThunkSE(SafetyHookContext& a_ctx)
		{
			if (ShouldStopMovement(reinterpret_cast<RE::Actor*>(a_ctx.rsi))) {
				a_ctx.r12 = (a_ctx.r12 & ~std::uintptr_t{ 0xFF }) | 1;
			}
		}

		static void ThunkAE(SafetyHookContext& a_ctx)
		{
			if (ShouldStopMovement(reinterpret_cast<RE::Actor*>(a_ctx.rdi))) {
				auto stop = reinterpret_cast<std::uint8_t*>(a_ctx.rbp + 0xA0);
				*stop = 1;
			}
		}

		static void ThunkVR(SafetyHookContext& a_ctx)
		{
			if (ShouldStopMovement(reinterpret_cast<RE::Actor*>(a_ctx.rdi))) {
				a_ctx.r13 = (a_ctx.r13 & ~std::uintptr_t{ 0xFF }) | 1;
			}
		}

		static inline SafetyHookMid hook;
	};

	class SetHeadingHook
	{
	public:
		static void Install()
		{
			REL::Relocation<std::uintptr_t> target{ RELOCATION_ID(36248, 37230) };
			hook = safetyhook::create_inline(target.address(), &Thunk);
			if (!hook) {
				logger::error("Failed to hook SetHeading!");
			}
		}

	private:
		static void Thunk(RE::Actor* a_actor, float a_heading)
		{
			if (ShouldStopMovement(a_actor)) {
				return;
			}

			hook.unsafe_call<void>(a_actor, a_heading);
		}

		static inline SafetyHookInline hook;
	};

	class CanBeKnockedDownHook
	{
	public:
		static void Install()
		{
			REL::Relocation<std::uintptr_t> target{ RELOCATION_ID(36486, 37485) };
			hook = safetyhook::create_inline(target.address(), &Thunk);
			if (!hook) {
				logger::error("Failed to hook CanBeKnockedDown!");
			}
		}

	private:
		static bool Thunk(RE::Actor* a_actor)
		{
			if (ShouldStopMovement(a_actor)) {
				return false;
			}

			return hook.unsafe_call<bool>(a_actor);
		}

		static inline SafetyHookInline hook;
	};

	void Install()
	{
		logger::info("Installing hooks...");
		ActorMoveHook::Install();
		SetHeadingHook::Install();
		CanBeKnockedDownHook::Install();
		logger::info("Hooks installation is complete.");
	}
}
