package inclassexercises

public class ParameterizedTests {

    public fun firstElement(x: Array<Int>, element: Int): Int {

        for ((i, elem) in x.withIndex()) {
            if (elem == element) {
                return i
            }
        }

        return -1
    }

}