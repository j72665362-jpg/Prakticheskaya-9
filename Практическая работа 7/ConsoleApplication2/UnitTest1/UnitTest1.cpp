#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TESTING
#include "..\ConsoleApplication2\ConsoleApplication2.cpp"
#include "..\ConsoleApplication1\ConsoleApplication1.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(PerimeterOperationsTests)
    {
    public:

        // ---------- Позитивные тесты ----------

        TEST_METHOD(TestSquarePerimeter_ValidSide_ReturnsCorrectPerimeter)
        {
            // Arrange
            double side = 5.0;
            // Act
            double result = PerimeterOperations::squarePerimeter(side);
            // Assert
            Assert::AreEqual(20.0, result, 0.0001);
        }

        TEST_METHOD(TestTrianglePerimeter_ValidSides_ReturnsCorrectPerimeter)
        {
            // Arrange
            double a = 3.0, b = 4.0, c = 5.0;
            // Act
            double result = PerimeterOperations::trianglePerimeter(a, b, c);
            // Assert
            Assert::AreEqual(12.0, result, 0.0001);
        }

        // ---------- Негативные тесты ----------

        TEST_METHOD(TestRectanglePerimeter_NegativeSide_ThrowsException)
        {
            // Assert (ожидаем исключение при вызове функции)
            Assert::ExpectException<std::invalid_argument>([] {
                PerimeterOperations::rectanglePerimeter(-4.0, 6.0);
                });
        }

        TEST_METHOD(TestTrianglePerimeter_ImpossibleTriangle_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                PerimeterOperations::trianglePerimeter(1.0, 2.0, 10.0);
                });
        }

        // ---------- Тест для функции напарника ----------
        // Структура напарника: AreaOperations (вариант 2), метод circleArea()
        TEST_METHOD(TestPartner_CircleArea_ValidRadius_ReturnsCorrectArea)
        {
            // Arrange
            double radius = 5.0;
            // Act
            double result = AreaCalculator::circleArea(radius);
            // Assert
            Assert::AreEqual(78.5398, result, 0.0001);
        }
    };
}
