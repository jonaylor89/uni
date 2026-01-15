package inclassexercises

import org.junit.jupiter.api.Assertions
import org.junit.jupiter.api.Test

internal class TestDrivenDevelopmentTest {

    @Test
    fun `iteration one`() {
        Assertions.assertEquals(2, TestDrivenDevelopment().sumSquares(1, 1))
    }

    @Test
    fun `iteration two`() {
        Assertions.assertEquals(41, TestDrivenDevelopment().sumSquares(4, 5))
    }
}