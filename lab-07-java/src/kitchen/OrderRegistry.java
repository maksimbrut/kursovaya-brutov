package kitchen;

import java.util.ArrayList;
import java.util.List;

public class OrderRegistry {
    private final int graceMinutes = 5;
    private final List<Order> orders = new ArrayList<>();

    public void add(Order order) {
        orders.add(order);
    }

    public long countLongWaiting() {
        return orders.stream()
                .filter(order -> order.waitMinutes() > graceMinutes)
                .count();
    }
}