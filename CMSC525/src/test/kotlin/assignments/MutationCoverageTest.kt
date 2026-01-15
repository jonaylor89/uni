package assignments

import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.MethodSource
import org.junit.jupiter.params.provider.Arguments
import org.junit.jupiter.api.Assertions.*

import java.util.stream.Stream

internal class GraphCoverageTest {

    fun cal(month1: Int, day1: Int, month2: Int, day2: Int, year: Int): Int {
        println(month1)
        println(day1)
        println(month2)
        println(day2)
        println(year)
        return 0
    }

     @ParameterizedTest
    @MethodSource("testArguments")
    fun `test mutation coverage`(month1: Int, day1: Int, month2: Int, day2: Int, year: Int, expected: Int) {
        assertEquals(cal(month1, day1, month2, day2), expected)
    }

    companion object {
        @JvmStatic
        fun testArguements() = Stream.of(
            Arguments.of(1, 1, 1, 1, 2021, 0),
            Arguments.of(1, 1, , 2, 2021, 1),
            Arguments.of(1, 1, 2, 1, 2021, 31),
            Arguments.of(1, 1, 2, 10, 2021, 41),
            Arguments.of(2, 1, 3, 1, 2021, 28),
            Arguments.of(2, 1, 3, 1, 2020, 29),
        )
    }
}