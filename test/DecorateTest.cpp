// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Christian Ewald

#include "TestHelpers/SomeClasses.h"

#include <Sioc/ContainerBuilder.h>
#include <gtest/gtest.h>

namespace Sioc {

using namespace TestHelpers;

namespace {

std::shared_ptr<Base> Decorate(const Container&, std::shared_ptr<Base> inner)
{
    return std::make_shared<BaseDecorator>(std::move(inner));
}

}

TEST(DecorateTest, ResolveReturnsTheDecoratorAroundTheRegistration)
{
    ContainerBuilder builder;
    const auto instance = std::make_shared<Derived>();
    builder.RegisterInstance(instance).As<Base>();

    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    const auto decorator = std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>());
    ASSERT_NE(nullptr, decorator);
    EXPECT_EQ(instance, decorator->inner_);
}

TEST(DecorateTest, TheDecoratorWrapsTheLastRegistrationBeforeIt)
{
    ContainerBuilder builder;
    const auto first = std::make_shared<Derived>();
    const auto last = std::make_shared<Derived>();
    builder.RegisterInstance(first).As<Base>();
    builder.RegisterInstance(last).As<Base>();

    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    EXPECT_EQ(last, std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>())->inner_);
}

TEST(DecorateTest, ResolveAllHasTheDecoratorInPlaceOfTheRegistration)
{
    ContainerBuilder builder;
    const auto first = std::make_shared<Derived>();
    const auto last = std::make_shared<Derived>();
    builder.RegisterInstance(first).As<Base>();
    builder.RegisterInstance(last).As<Base>();

    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    const auto all = sut.ResolveAll<Base>();
    ASSERT_EQ(2U, all.size());
    EXPECT_EQ(first, all[0]);
    EXPECT_EQ(last, std::dynamic_pointer_cast<BaseDecorator>(all[1])->inner_);
}

TEST(DecorateTest, DecoratorsStackInTheirOrder)
{
    ContainerBuilder builder;
    const auto instance = std::make_shared<Derived>();
    builder.RegisterInstance(instance).As<Base>();

    builder.Decorate<Base>(Decorate);
    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    const auto outer = std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>());
    ASSERT_NE(nullptr, outer);
    const auto inner = std::dynamic_pointer_cast<BaseDecorator>(outer->inner_);
    ASSERT_NE(nullptr, inner);
    EXPECT_EQ(instance, inner->inner_);
}

TEST(DecorateTest, ARegistrationAfterTheDecoratorWins)
{
    ContainerBuilder builder;
    const auto later = std::make_shared<Derived>();
    builder.RegisterType<Derived>().As<Base>();
    builder.Decorate<Base>(Decorate);

    builder.RegisterInstance(later).As<Base>();
    const auto sut = builder.Build();

    EXPECT_EQ(later, sut.Resolve<Base>());
}

TEST(DecorateTest, TheRegistrationsOtherTypesStayUndecorated)
{
    ContainerBuilder builder;
    const auto instance = std::make_shared<Derived>();
    builder.RegisterInstance(instance).As<Base>().As<Middle>();

    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    EXPECT_EQ(instance, sut.Resolve<Middle>());
}

TEST(DecorateTest, AnUnmodifiedDecoratorIsTransient)
{
    ContainerBuilder builder;
    builder.RegisterType<Derived>().As<Base>().SingleInstance();

    builder.Decorate<Base>(Decorate);
    const auto sut = builder.Build();

    const auto resolved1 = std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>());
    const auto resolved2 = std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>());
    EXPECT_NE(resolved1, resolved2);
    EXPECT_EQ(resolved1->inner_, resolved2->inner_);
}

TEST(DecorateTest, ASingleInstanceDecoratorResolvesAlwaysTheSameInstance)
{
    ContainerBuilder builder;
    builder.RegisterType<Derived>().As<Base>();

    builder.Decorate<Base>(Decorate).SingleInstance();
    const auto sut = builder.Build();

    EXPECT_EQ(sut.Resolve<Base>(), sut.Resolve<Base>());
}

TEST(DecorateTest, TheDecoratorResolvesItsDependenciesFromTheBuiltContainer)
{
    ContainerBuilder builder;
    builder.RegisterType<Derived>().As<Base>();
    builder.Register(TYPE(IntHolder, 42));

    builder.Decorate<Base>([](const Container& c, std::shared_ptr<Base> inner) -> std::shared_ptr<Base> {
        EXPECT_EQ(42, c.Resolve<IntHolder>()->value_);
        return std::make_shared<BaseDecorator>(std::move(inner));
    });
    const auto sut = builder.Build();

    EXPECT_NE(nullptr, std::dynamic_pointer_cast<BaseDecorator>(sut.Resolve<Base>()));
}

#ifndef NDEBUG
TEST(DecorateDeathTest, DecoratingATypeThatIsntRegisteredAsserts)
{
    ContainerBuilder builder;

    EXPECT_DEATH(builder.Decorate<Base>(Decorate), "isn't registered");
}
#endif

}
