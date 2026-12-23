// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Christian Ewald

#pragma once

#include "InstanceFactory.h"

#include <memory>
#include <utility>

namespace Sioc { namespace Detail {

/// Sets the lifetime of a decorator, which is transient unless modified.
template<typename T>
class DecorationModifier
{
public:
    explicit DecorationModifier(std::shared_ptr<InstanceFactory<T>> instanceFactory)
        : instanceFactory_(std::move(instanceFactory))
    {
    }

    DecorationModifier& SingleInstance()
    {
        instanceFactory_->SetLifeCyclePolicy(LifeCyclePolicy::SingleInstance);
        return *this;
    }

    DecorationModifier& WeakSingleInstance()
    {
        instanceFactory_->SetLifeCyclePolicy(LifeCyclePolicy::WeakSingleInstance);
        return *this;
    }

private:
    std::shared_ptr<InstanceFactory<T>> instanceFactory_;
};

}}
