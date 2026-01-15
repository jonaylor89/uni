package inclassexercises;

import org.junit.jupiter.api.Assertions;
import org.junit.jupiter.api.Test;

interface RankingService {
    int getRank();
}

public class Customer {
    public Customer() {
        return
    }
}

public class ReservationService {

    private RankingService rankingService;

    public ReservationService() {
        rankingService = new FancyRankingService();
    }

    public setRankingService(RankingService rankingService) {
        this.rankingService = rankingService;
    }

    public void reserve(Customer customer) {
        // more code that uses the ranking service, e.g. by calling
        // getRank(Customer customer) on the rankingService object.
    }
}

public class FakeRankingService extends RankingService {
    int getRank() {
        return 1;
    }
}

public class TestDouble {

    @Test
    void testReservationService() {
        ReservationService reservationService = new ReservationService();
        RankingService fakeRankingService = new FakeRankingService();
        // RankingService mockedRankingService = mock(FancyRankingService.class);
        // how can I make the reservation service use my fake ranking service?

        reservationService.setRankingService(fakeRankingService);
        // reservationService.setRankingService(mockedRankingService);
    }
}