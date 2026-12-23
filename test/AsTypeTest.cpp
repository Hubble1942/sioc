// SPDX-License-Identifier: MIT
// Copyright (c) 2014 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <gtest/gtest.h>

namespace Sioc {

using namespace TestHelpers;

TEST(AsTypeTest, InheritedTypesArentImplicitlyRegistered)
{
    ContainerBuilder builder;

    builder.RegisterType<Derived>();

    const auto sut = builder.Build();

    EXPECT_NE(nullptr, sut.Resolve<Derived>());
    EXPECT_EQ(nullptr, sut.Resolve<Middle>());
    EXPECT_EQ(nullptr, sut.Resolve<Base>());
}

TEST(AsTypeTest, ExplicitRegisterInheritedTypes)
{
    ContainerBuilder builder;

    builder.RegisterType<Derived>().As<Base>();

    const auto sut = builder.Build();

    EXPECT_NE(nullptr, sut.Resolve<Derived>());
    EXPECT_EQ(nullptr, sut.Resolve<Middle>());
    EXPECT_NE(nullptr, sut.Resolve<Base>());
}

TEST(AsTypeTest, ExplicitRegisterAllInheritedTypes)
{
    ContainerBuilder builder;

    builder.RegisterType<Derived>().As<Base>().As<Middle>();

    const auto sut = builder.Build();

    EXPECT_NE(nullptr, sut.Resolve<Derived>());
    EXPECT_NE(nullptr, sut.Resolve<Middle>());
    EXPECT_NE(nullptr, sut.Resolve<Base>());
}

TEST(AsTypeTest, TheOriginallyRegisteredTypeIsResolved)
{
    ContainerBuilder builder;

    builder.RegisterType<Derived>().As<Base>();

    const auto sut = builder.Build();

    EXPECT_NE(nullptr, std::dynamic_pointer_cast<Middle>(sut.Resolve<Base>()));
    EXPECT_NE(nullptr, std::dynamic_pointer_cast<Derived>(sut.Resolve<Base>()));
}

TEST(AsTypeTest, AsDoesNotSumUp)
{
    ContainerBuilder builder;

    builder.RegisterType<Base>().As<Base>().As<Base>().As<Base>().As<Base>();

    const auto sut = builder.Build();

    EXPECT_EQ(1U, sut.ResolveAll<Base>().size());
}

}
