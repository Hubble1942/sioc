// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Christian Ewald

// Uses all features of Sioc, so the templates get instantiated with C++17.

#include <Sioc/ContainerBuilder.h>
#include <Sioc/Lazy.h>

namespace Sioc { namespace Cpp17Check {

namespace {

class A
{
};

class B
{
public:
    explicit B(const std::shared_ptr<A>&) {}
};

class C
{
public:
    C(const std::vector<std::shared_ptr<A>>&, const std::function<std::shared_ptr<A>()>&, const Lazy<A>&) {}
};

class D
{
public:
    D(A& a, std::weak_ptr<A> weak, std::shared_ptr<A> shared)
        : a_(&a), weak_(std::move(weak)), shared_(std::move(shared))
    {
    }

    A* a_;
    std::weak_ptr<A> weak_;
    std::shared_ptr<A> shared_;
};

}

// NOLINTNEXTLINE(misc-use-internal-linkage): unused, an internal function would be a warning
void UseAllFeatures()
{
    ContainerBuilder builder;

    builder.RegisterType<A>().Named<A>("a").SingleInstance();
    builder.RegisterInstance(std::make_shared<A>()).WeakSingleInstance();
    builder.Register(TYPE(B, INJECT_NAMED(A, "a")));
    builder.Register(FACTORY(std::make_shared<C>(INJECT_ALL(A), INJECT_FACTORY(A), INJECT_LAZY(A))));
    builder.Register(TYPE(D, INJECT(A), INJECT(A), INJECT(A)));
    builder.Decorate<A>([](const Container&, std::shared_ptr<A> a) { return a; }).SingleInstance();
    builder.Decorate<B>([](const Container&, std::shared_ptr<B> b) { return b; }).WeakSingleInstance();

    const auto container = builder.Build();

    container.Resolve<B>();
    container.ResolveAll<C>();
    container.Resolve<D>();
}

}}
