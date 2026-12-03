#include "CppUnitTest.h"

#include <Engine/Core/GameManager.h>
#include <Engine/UI/PaginatedMenu.h>
#include <Fakes/Renderer/FakeRenderer.h>
#include <Fakes/UI/TestableMenu.h>
#include <TestHelpers/TestDefaultLoggerHelper.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Engine
{
    namespace UI
    {
        TEST_CLASS(PaginatedMenuTests)
        {
        public:

            // ======================================================
            // AddMenu
            // ======================================================

            TEST_METHOD(PaginatedMenu_AddMenu_RejectsNullMenu)
            {
                PaginatedMenu pm;

                auto menu = pm.AddMenu(nullptr);
                Assert::IsNull(menu);
            }

            TEST_METHOD(PaginatedMenu_AddMenu_AddsAndReturnsValidMenu)
            {
                auto menu = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr = menu.get();
                Assert::IsNotNull(rawMenuPtr);

                PaginatedMenu pm;

                auto retMenuPtr = pm.AddMenu(menu);

                Assert::IsTrue(rawMenuPtr == retMenuPtr);
            }

            // ======================================================
            // GetMenuByNumber
            // ======================================================

            TEST_METHOD(PaginatedMenu_GetMenuByNumber_ReturnsNullWhenEmpty)
            {
                PaginatedMenu pm;

                auto menu = pm.GetMenuByNumber(0);
                Assert::IsNull(menu);
            }

            TEST_METHOD(PaginatedMenu_GetMenuByNumber_ReturnsNullIfIndexIsInvalid)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                auto menu = pm.GetMenuByNumber(-1);
                Assert::IsNull(menu);

                menu = pm.GetMenuByNumber(2);
                Assert::IsNull(menu);
            }

            TEST_METHOD(PaginatedMenu_GetMenuByNumber_ReturnsTheCorrectMenu)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                auto menu = pm.GetMenuByNumber(0);
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr1 == menu);

                menu = pm.GetMenuByNumber(1);
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr2 == menu);
            }


            // ======================================================
            // SetCurrentMenuNumber
            // ======================================================

            TEST_METHOD(PaginatedMenu_SetCurrentMenuNumber_ChangesTheCurrentMenu)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                Assert::AreEqual(0, pm.GetCurrentMenuNumber());

                auto menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr1 == menu);

                pm.SetCurrentMenuNumber(1);

                Assert::AreEqual(1, pm.GetCurrentMenuNumber());

                menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr2 == menu);
            }

            TEST_METHOD(PaginatedMenu_SetCurrentMenuNumber_PreservesCurrentMenuIfIndexIsInvalid)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                Assert::AreEqual(0, pm.GetCurrentMenuNumber());

                auto menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr1 == menu);

                pm.SetCurrentMenuNumber(1);

                pm.SetCurrentMenuNumber(-1);

                Assert::AreEqual(1, pm.GetCurrentMenuNumber());

                menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr2 == menu);

                pm.SetCurrentMenuNumber(2);

                Assert::AreEqual(1, pm.GetCurrentMenuNumber());

                menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr2 == menu);
            }

            // ======================================================
            // GetCurrentMenu
            // ======================================================

            TEST_METHOD(PaginatedMenu_GetCurrentMenu_ReturnsNullIfEmpty)
            {
                PaginatedMenu pm;

                Assert::IsNull(pm.GetCurrentMenu());
            }

            TEST_METHOD(PaginatedMenu_GetCurrentMenu_ReturnsSelectedMenu)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                Assert::AreEqual(0, pm.GetCurrentMenuNumber());

                auto menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr1 == menu);

                pm.SetCurrentMenuNumber(1);

                menu = pm.GetCurrentMenu();
                Assert::IsNotNull(menu);

                Assert::IsTrue(rawMenuPtr2 == menu);
            }

            // ======================================================
            // Update
            // ======================================================

            TEST_METHOD(PaginatedMenu_Update_DoesNothingIfEmpty)
            {
                PaginatedMenu pm;

                pm.Update(0.6f);
            }

            TEST_METHOD(PaginatedMenu_Update_UpdatesOnlyTheCurrentMenu)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                pm.SetCurrentMenuNumber(1);

                pm.Update(0.6f);

                Assert::AreEqual(1, pm.GetCurrentMenuNumber());

                Assert::AreEqual(0, rawMenuPtr1->updateCallCount);
                Assert::AreEqual(1, rawMenuPtr2->updateCallCount);
            }

            // ======================================================
            // Render
            // ======================================================

            TEST_METHOD(PaginatedMenu_Render_DoesNothingIfRendererIsNull)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                pm.Render(nullptr);

                Assert::AreEqual(0, pm.GetCurrentMenuNumber());

                Assert::AreEqual(0, rawMenuPtr1->renderCallCount);
                Assert::AreEqual(0, rawMenuPtr2->renderCallCount);
            }

            TEST_METHOD(PaginatedMenu_Render_DoesNothingIfEmpty)
            {
                PaginatedMenu pm;

                FakeRenderer fr;

                pm.Render(&fr);
            }

            TEST_METHOD(PaginatedMenu_Render_RendersOnlyTheCurrentMenu)
            {
                auto menu1 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(3u, 4u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(500, 350)
                        )
                    },
                    Vector2f(600.f, 400.f)
                );

                auto rawMenuPtr1 = menu1.get();
                Assert::IsNotNull(rawMenuPtr1);

                auto menu2 = std::make_shared<TestableMenu>(
                    MenuConfig{
                        .outlineThickness = 2.f,
                        .dimensions = Vector2u(4u, 3u),
                        .positionData = MenuPositionData(
                            MenuPositionMode::Centered,
                            Vector2f(350, 500)
                        )
                    },
                    Vector2f(400.f, 600.f)
                );

                auto rawMenuPtr2 = menu2.get();
                Assert::IsNotNull(rawMenuPtr2);

                PaginatedMenu pm;

                pm.AddMenu(menu1);
                pm.AddMenu(menu2);

                FakeRenderer fr;

                pm.SetCurrentMenuNumber(1);

                pm.Render(&fr);

                Assert::AreEqual(1, pm.GetCurrentMenuNumber());

                Assert::AreEqual(0, rawMenuPtr1->renderCallCount);
                Assert::AreEqual(1, rawMenuPtr2->renderCallCount);
            }
        };
    }
}