package inclassexercises

import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.MethodSource
import org.junit.jupiter.params.provider.Arguments

import org.junit.jupiter.api.Assertions.*

import java.util.stream.Stream

internal class ParameterizedTestsTest {

    @ParameterizedTest
    @MethodSource("functionArguments")
    fun `parameterized test for firstElement function`(testArray: Array<Int>, testElem: Int, expected: Int) {

        val actual = ParameterizedTests().firstElement(testArray, testElem)

        assertEquals(actual, expected)
    }

    companion object {
        @JvmStatic
        fun functionArguments() = Stream.of(
            Arguments.of(arrayOf(1, 2, 3, 4, 5), 1, 0),
            Arguments.of(arrayOf(1, 2, 3, 4, 5), 3, 2),
            Arguments.of(arrayOf(1, 2, 3, 4, 5), 5, 4),
            Arguments.of(arrayOf(1, 2, 3, 4, 5), 6, -1),
            Arguments.of(arrayOf(10, 9, 8, 7, 6, 5), 6, 4),
            Arguments.of(arrayOf(10, 9, 8, 7, 6, 5), 1, -1),
            Arguments.of(arrayOf(-10, -9, -8), -9, 1),
            Arguments.of(Array<Int>(0) {_ -> return null }, 0, -1),
        )
    }
}