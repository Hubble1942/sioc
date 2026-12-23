// SPDX-License-Identifier: MIT
// Copyright (c) 2014 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <gtest/gtest.h>

namespace Sioc {

using namespace TestHelpers;

TEST(NamedTest, RightNameGivesInstance)
{
    ContainerBuilder builder;

    builder.RegisterType<A>().Named<A>("Foo");

    const auto sut = builder.Build();

    auto resolved = sut.ResolveNamed<A>("Foo");

    ASSERT_NE(nullptr, resolved);
}

TEST(NamedTest, WrongNameGivesNoInstance)
{
    ContainerBuilder builder;

    builder.RegisterType<A>().Named<A>("Foo");

    const auto sut = builder.Build();

    auto resolved = sut.ResolveNamed<A>("Bar");

    ASSERT_EQ(nullptr, resolved);
}

TEST(NamedTest, StillAccessibleWithoutName)
{
    ContainerBuilder builder;

    builder.RegisterType<A>().Named<A>("Foo");

    const auto sut = builder.Build();

    auto resolved = sut.Resolve<A>();

    ASSERT_NE(nullptr, resolved);
}

}
