// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Christian Ewald

#pragma once

#include "Container.h"
#include "Detail/ActivatorRegistry.h"
#include "Detail/DecorationModifier.h"
#include "Detail/DeduceReturnType.h"
#include "Detail/GenericActivator.h"
#include "Detail/InstanceFactory.h"
#include "Detail/RegistrationModifier.h"
#include "Detail/TypeInfo.h"

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

namespace Sioc {

/// Takes the registrations and builds the container that resolves them: nothing resolves before `Build()`, nothing
/// registers after it.
class ContainerBuilder
{
public:
    ContainerBuilder() = default;
    ContainerBuilder(const ContainerBuilder&) = delete;
    ContainerBuilder& operator=(const ContainerBuilder&) = delete;

    /// Registers a delegate that takes the `const Container&` and returns a `std::shared_ptr` to the
    /// instance.
    template<typename D, typename T = typename Detail::DeduceReturnType<D>::Type>
    Detail::RegistrationModifier<T> Register(D delegate)
    {
        assert(!built_ && "the container is already built");

        const auto instanceFactory = std::make_shared<Detail::InstanceFactory<T>>(std::move(delegate));

        Detail::RegistrationModifier<T> registrationModifier(registry_, instanceFactory);

        registrationModifier.template As<T>();

        return registrationModifier;
    }

    /// Registers a default constructible type.
    template<typename T>
    Detail::RegistrationModifier<T> RegisterType()
    {
        static_assert(std::is_default_constructible_v<T>, "T must be default constructible");

        return Register([](const Container&) { return std::make_shared<T>(); });
    }

    /// Registers an existing instance, which every resolve returns.
    template<typename T>
    Detail::RegistrationModifier<T> RegisterInstance(std::shared_ptr<T> instance)
    {
        return Register([instance = std::move(instance)](const Container&) { return instance; });
    }

    /// Wraps the registration that `Resolve<T>()` returns so far in a decorator: `delegate` takes the
    /// `const Container&` and that registration's `std::shared_ptr<T>`, and returns the decorator's. The
    /// registration's other types and the earlier registrations of `T` stay undecorated; a later registration of
    /// `T` wins over the decorator.
    template<typename T, typename D>
    Detail::DecorationModifier<T> Decorate(D delegate)
    {
        assert(!built_ && "the container is already built");

        const auto id = Detail::TypeInfo::Id<T>("");
        const auto& activators = registry_.GetAllForType(id);
        assert(!activators.empty() && "the decorated type isn't registered");
        auto inner = activators.empty() ? nullptr : activators.back();

        auto instanceFactory = std::make_shared<Detail::InstanceFactory<T>>(
            [inner, delegate = std::move(delegate)](const Container& container) -> std::shared_ptr<T> {
                return delegate(
                    container, inner ? std::static_pointer_cast<T>(inner->Activate(container)) : std::shared_ptr<T>());
            });
        auto decorator = std::make_shared<Detail::GenericActivator<T, T>>(instanceFactory);

        if (inner)
        {
            registry_.ReplaceLast(id, std::move(decorator));
        }
        else
        {
            registry_.Insert(id, std::move(decorator));
        }

        return Detail::DecorationModifier<T>(std::move(instanceFactory));
    }

    /// Returns the container that resolves the registrations; the builder takes none afterwards.
    Container Build()
    {
        assert(!built_ && "the container is already built");

        built_ = true;

        return Container(std::move(registry_));
    }

private:
    Detail::ActivatorRegistry registry_;
    bool built_ = false;
};

}
