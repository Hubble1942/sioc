// SPDX-License-Identifier: MIT
// Copyright (c) 2014 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <gtest/gtest.h>

namespace Sioc {

using namespace TestHelpers;

TEST(LifetimeTest, UnmodifiedRegistrationIsTransient)
{
    ContainerBuilder builder;

    builder.RegisterType<A>();

    const auto sut = builder.Build();

    auto resolved1 = sut.Resolve<A>();
    auto resolved2 = sut.Resolve<A>();

    EXPECT_NE(resolved1, resolved2);
}

TEST(LifetimeTest, SingleInstanceResolvesAlwaysTheSameInstance)
{
    ContainerBuilder builder;

    builder.RegisterType<A>().SingleInstance();

    const auto sut = builder.Build();

    void* address = nullptr;

    {
        auto resolved1 = sut.Resolve<A>();
        auto resolved2 = sut.Resolve<A>();

        EXPECT_EQ(resolved1, resolved2);

        address = resolved1.get();
    }

    {
        auto resolved3 = sut.Resolve<A>();

        EXPECT_EQ(address, resolved3.get());
    }
}

TEST(LifetimeTest, WeakSingleInstanceResolvesTheSameInstanceWhileItIsExternallyHeld)
{
    ContainerBuilder builder;

    builder.RegisterType<A>().WeakSingleInstance();

    const auto sut = builder.Build();

    void* address = nullptr;

    {
        auto resolved1 = sut.Resolve<A>();
        auto resolved2 = sut.Resolve<A>();

        EXPECT_EQ(resolved1, resolved2);

        address = resolved1.get();
    }

    {
        auto resolved3 = sut.Resolve<A>();

        EXPECT_NE(address, resolved3.get());
    }
}

}
