#include "CppUnitTest.h"

#include <Utilities/ShapeMath.h>
#include <Utilities/Vector2.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Utilities
{
	TEST_CLASS(ShapeMathTests)
	{
	public:
		// ======================================================
		// CalculateRotatedRectangleCorners
		// ======================================================

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesUnrotatedCorners)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = 0.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{-4.f, -2.f},
				{4.f,  -2.f},
				{4.f,  2.f},
				{-4.f, 2.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersAt90Degrees)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = 90.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{2.f,  -4.f},
				{2.f,  4.f},
				{-2.f, 4.f},
				{-2.f, -4.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersAt180Degrees)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = 180.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{4.f,  2.f},
				{-4.f, 2.f},
				{-4.f, -2.f},
				{4.f,  -2.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersAt45Degrees)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = 45.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{ -1.414214f, -4.242641f },
				{  4.242641f,  1.414214f },
				{  1.414214f,  4.242641f },
				{ -4.242641f, -1.414214f }
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersAtNegativeAngle)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = -90.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{-2.f, 4.f},
				{-2.f, -4.f},
				{2.f,  -4.f},
				{2.f,  4.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersWithOffsetCentre)
		{
			Vector2f corners[4];
			Vector2f centre(10.f, 20.f);
			Vector2f size(8.f, 4.f);
			float angle = 90.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{12.f, 16.f},
				{12.f, 24.f},
				{8.f,  24.f},
				{8.f,  16.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}

		TEST_METHOD(ShapeMath_CalculateRotatedRectangleCorners_CalculatesCornersAt360Degrees)
		{
			Vector2f corners[4];
			Vector2f size(8.f, 4.f);
			Vector2f centre(0.f, 0.f);
			float angle = 360.f;

			ShapeMath::CalculateRotatedRectangleCorners(corners, centre, size, angle);

			Vector2f expected[4] =
			{
				{-4.f, -2.f},
				{4.f,  -2.f},
				{4.f,  2.f},
				{-4.f, 2.f}
			};

			Assert::AreEqual(expected[0].x, corners[0].x, 0.0001f);
			Assert::AreEqual(expected[0].y, corners[0].y, 0.0001f);

			Assert::AreEqual(expected[1].x, corners[1].x, 0.0001f);
			Assert::AreEqual(expected[1].y, corners[1].y, 0.0001f);

			Assert::AreEqual(expected[2].x, corners[2].x, 0.0001f);
			Assert::AreEqual(expected[2].y, corners[2].y, 0.0001f);

			Assert::AreEqual(expected[3].x, corners[3].x, 0.0001f);
			Assert::AreEqual(expected[3].y, corners[3].y, 0.0001f);
		}
	};
}