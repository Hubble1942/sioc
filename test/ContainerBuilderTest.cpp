// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <functional>
#include <gtest/gtest.h>
#include <memory>
#include <utility>

namespace Sioc {

using namespace TestHelpers;

namespace {

class AFactoryHolder
{
public:
    explicit AFactoryHolder(std::function<std::shared_ptr<A>()> factory) : factory_(std::move(factory)) {}

    std::function<std::shared_ptr<A>()> factory_;
};

}

TEST(ContainerBuilderTest, TheBuiltContainerResolvesTheRegistrations)
{
    ContainerBuilder builder;
    builder.RegisterType<A>();
    builder.Register(TYPE(IntHolder, 42));

    const auto sut = builder.Build();

    EXPECT_NE(nullptr, sut.Resolve<A>());
    EXPECT_EQ(42, sut.Resolve<IntHolder>()->value_);
}

TEST(ContainerBuilderTest, AContainerBuiltWithoutRegistrationsResolvesNothing)
{
    ContainerBuilder builder;

    const auto sut = builder.Build();

    EXPECT_EQ(nullptr, sut.Resolve<A>());
}

TEST(ContainerBuilderTest, AnInjectedFactoryResolvesFromTheBuiltContainer)
{
    ContainerBuilder builder;
    builder.RegisterType<A>().SingleInstance();
    builder.Register(TYPE(AFactoryHolder, INJECT_FACTORY(A)));

    const auto sut = builder.Build();

    EXPECT_EQ(sut.Resolve<A>(), sut.Resolve<AFactoryHolder>()->factory_());
}

#ifndef NDEBUG
TEST(ContainerBuilderDeathTest, RegisteringAfterBuildAsserts)
{
    ContainerBuilder builder;
    const auto container = builder.Build();

    EXPECT_DEATH(builder.RegisterType<A>(), "already built");
}

TEST(ContainerBuilderDeathTest, BuildingTwiceAsserts)
{
    ContainerBuilder builder;
    const auto container = builder.Build();

    EXPECT_DEATH(builder.Build(), "already built");
}
#endif

}
