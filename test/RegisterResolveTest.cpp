// SPDX-License-Identifier: MIT
// Copyright (c) 2014 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <gtest/gtest.h>

namespace Sioc {

using namespace TestHelpers;

TEST(RegisterResolveTest, SimpleRegisterResolveOfDefaultConstructibleType)
{
    ContainerBuilder builder;

    builder.RegisterType<A>();

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<A>();

    ASSERT_NE(nullptr, resolved);
}

TEST(RegisterResolveTest, AggregateType)
{
    ContainerBuilder builder;

    builder.RegisterType<A>();
    builder.RegisterType<B>();
    builder.RegisterType<C>();
    builder.Register(TYPE(Aggregate, INJECT(A), INJECT(B), INJECT(C)));

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<Aggregate>();

    ASSERT_NE(nullptr, resolved);
    EXPECT_NE(nullptr, resolved->a_);
    EXPECT_NE(nullptr, resolved->b_);
    EXPECT_NE(nullptr, resolved->c_);
}

TEST(RegisterResolveTest, InjectIndependentOfTheContainer)
{
    ContainerBuilder builder;

    builder.Register(TYPE(Aggregate, std::make_shared<A>(), std::make_shared<B>(), std::make_shared<C>()));

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<Aggregate>();

    ASSERT_NE(nullptr, resolved);
}

TEST(RegisterResolveTest, MultipleRegistrationToSameTypeResolvesToLast)
{
    ContainerBuilder builder;

    builder.Register(TYPE(IntHolder, 42));
    builder.Register(TYPE(IntHolder, 4711));
    builder.Register(TYPE(IntHolder, 31415));

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<IntHolder>();

    ASSERT_NE(nullptr, resolved);
    EXPECT_EQ(31415, resolved->value_);
}

TEST(RegisterResolveTest, ResolveAllGetsAll)
{
    ContainerBuilder builder;

    builder.Register(TYPE(IntHolder, 42));
    builder.Register(TYPE(IntHolder, 4711));
    builder.Register(TYPE(IntHolder, 31415));

    const auto sut = builder.Build();

    auto all = sut.ResolveAll<IntHolder>();

    ASSERT_EQ(3U, all.size());
    EXPECT_EQ(42, all[0]->value_);
    EXPECT_EQ(4711, all[1]->value_);
    EXPECT_EQ(31415, all[2]->value_);
}

TEST(RegisterResolveTest, RegisterInstance)
{
    ContainerBuilder builder;
    auto instance = std::make_shared<A>();

    builder.RegisterInstance(instance);

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<A>();

    ASSERT_EQ(instance, resolved);
}

TEST(RegisterResolveTest, FactoryStatementReturningReference)
{
    ContainerBuilder builder;
    auto instance = std::make_shared<A>();
    const auto& reference = instance;

    builder.Register(FACTORY(reference));

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<A>();

    ASSERT_EQ(instance, resolved);
}

}
