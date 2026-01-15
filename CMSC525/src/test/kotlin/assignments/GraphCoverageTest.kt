package assignments

import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.MethodSource
import org.junit.jupiter.params.provider.Arguments
import org.junit.jupiter.api.Assertions.*

import org.junit.jupiter.api.BeforeEach

import java.util.stream.Stream


internal class GraphCoverageTest {

    fun lcs(x: String, y: String): String {
        println(x)
        println(y)
        return ""
    }

    @ParameterizedTest
    @MethodSource("testArguments")
    fun `test graph coverage`(str1: String, str2: String, expected: String) {
        assertEquals(lcs(str1, str2), expected)
    }

    companion object {
        @JvmStatic
        fun testArguements() = Stream.of(
            Arguments.of("GGCACCACG", "ACGGCGGATACG", ""),
        )
    }

}