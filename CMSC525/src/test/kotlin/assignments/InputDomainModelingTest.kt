package assignments

import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.MethodSource
import org.junit.jupiter.params.provider.Arguments
import org.junit.jupiter.api.Assertions.*

import java.util.stream.Stream
import java.util.BitSet
import org.junit.jupiter.api.BeforeEach


internal class InputDomainModelingTest {

    var testSet: BitSet = BitSet()

    @BeforeEach
    fun initEach() {
        testSet = BitSet()
    }

    @ParameterizedTest
    @MethodSource("constructorArguments")
    fun testConstructor(argument: Int, throws: Boolean) {
        if (throws) {
            assertThrows(NegativeArraySizeException::class.java) {
                testSet.set(argument)
            }
        } else {
            assertNotNull(BitSet(argument))
        }
    }

    @ParameterizedTest
    @MethodSource("getSetFlipArguments")
    fun testGet(argument: Int, throws: Boolean) {
        if (throws) {
            assertThrows(NegativeArraySizeException::class.java) {
                testSet.get(argument)
            }
        } else {
            assertEquals(testSet.get(argument), false)
        }
    }

    @ParameterizedTest
    @MethodSource("getSetFlipArguments")
    fun testSet(argument: Int, throws: Boolean) {
        if (throws) {
            assertThrows(NegativeArraySizeException::class.java) {
                testSet.set(argument)
            }
        } else {
            testSet.set(argument)
            assertEquals(testSet.get(argument), true)
        }
    }

    @ParameterizedTest
    @MethodSource("getSetFlipArguments")
    fun testFlip1(argument: Int, throws: Boolean) {
        if (throws) {
            assertThrows(NegativeArraySizeException::class.java) {
            }
        } else {
            testSet.flip(argument)
            assertEquals(testSet.get(argument), true)
        }
    }

    @ParameterizedTest
    @MethodSource("getSetFlipArguments")
    fun testFlip2(argument: Int, throws: Boolean) {
        if (throws) {
            assertThrows(NegativeArraySizeException::class.java) {
            }
        } else {
            testSet.flip(argument)
            testSet.flip(argument)
            assertEquals(testSet.get(argument), false)
        }
    }

    companion object {
        @JvmStatic
        fun constructorArguements() = Stream.of(
            Arguments.of(-1, true),
            Arguments.of(0, false),
            Arguments.of(5, false),
        )

        @JvmStatic
        fun getSetFlipArguements() = Stream.of(
            Arguments.of(-1, true),
            Arguments.of(1, false),
        )
    }
}