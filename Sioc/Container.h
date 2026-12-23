// SPDX-License-Identifier: MIT
// Copyright (c) 2014 Christian Ewald

#pragma once

#include "Detail/ActivatorRegistry.h"
#include "Detail/IActivator.h"
#include "Detail/IsCompleteType.h"
#include "Detail/TypeInfo.h"
#include "Injected.h"

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace Sioc {

/// The simple inversion of control container: resolves the registrations a `ContainerBuilder` took. It is neither
/// copied nor moved, since the factories that `INJECT_FACTORY` and `INJECT_LAZY` inject keep a reference to it.
class Container
{
public:
    Container(const Container&) = delete;
    Container& operator=(const Container&) = delete;
    Container(Container&&) = delete;
    Container& operator=(Container&&) = delete;
    ~Container() = default;

    /// Returns an empty `std::shared_ptr` if `T` isn't registered; of several registrations, the last one
    /// wins.
    template<typename T>
    std::shared_ptr<T> Resolve() const
    {
        static_assert(Detail::IsCompleteType<T>(), "Resolved types must be complete");

        return ResolveNamed<T>("");
    }

    /// Returns an empty `std::shared_ptr` if `T` isn't registered with `name`; of several registrations,
    /// the last one wins.
    template<typename T>
    std::shared_ptr<T> ResolveNamed(const std::string& name) const
    {
        static_assert(Detail::IsCompleteType<T>(), "Resolved types must be complete");

        const auto& activators = registry_.GetAllForType(Detail::TypeInfo::Id<T>(name));

        if (!activators.empty())
        {
            return std::static_pointer_cast<T>(activators.back()->Activate(*this));
        }

        return std::shared_ptr<T>();
    }

    /// Resolves every unnamed registration of `T`, in the order of registration.
    template<typename T>
    std::vector<std::shared_ptr<T>> ResolveAll() const
    {
        static_assert(Detail::IsCompleteType<T>(), "Resolved types must be complete");

        const auto& activators = registry_.GetAllForType(Detail::TypeInfo::Id<T>(""));

        std::vector<std::shared_ptr<T>> instances;
        instances.reserve(activators.size());

        for (const auto& activator : activators)
        {
            instances.push_back(std::static_pointer_cast<T>(activator->Activate(*this)));
        }

        return instances;
    }

private:
    friend class ContainerBuilder;

    explicit Container(Detail::ActivatorRegistry registry) : registry_(std::move(registry)) {}

    Detail::ActivatorRegistry registry_;
};

#define TYPE(type, ...)                                      \
    [=](const Sioc::Container& c) -> std::shared_ptr<type> { \
        (void)c;                                             \
        return std::make_shared<type>(__VA_ARGS__);          \
    }
#define FACTORY(statement)          \
    [=](const Sioc::Container& c) { \
        (void)c;                    \
        return statement;           \
    }
#define INJECT(type) Sioc::Injected<type>(c.Resolve<type>())
#define INJECT_FACTORY(type) [&c]() { return c.Resolve<type>(); }
#define INJECT_NAMED(type, name) Sioc::Injected<type>(c.ResolveNamed<type>(name))
#define INJECT_ALL(type) c.ResolveAll<type>()

}
