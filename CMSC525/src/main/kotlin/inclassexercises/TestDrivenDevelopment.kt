package inclassexercises

import kotlin.math.pow

public class TestDrivenDevelopment {
    /**
     * Sums up the squares of the integers
     * in the range between the two parameters* start and finish inclusively.
     * @return the computed sum of squares
     */
//    public fun sumSquares(start: Int, end: Int): Long {
//        return 0 // INITIAL
//    }

//    public fun sumSquares(start: Int, end: Int): Long {
//        return 1 // FIRST ITERATION
//    }

    public fun sumSquares(start: Int, end: Int): Long {
        return (
           start.toDouble().pow(2) +
           end.toDouble().pow(2)
        ).toLong() // FINAL
    }
}