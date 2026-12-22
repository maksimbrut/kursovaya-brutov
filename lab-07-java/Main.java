import kitchen.*;

import java.util.*;
import java.util.function.IntFunction;
import java.util.stream.Collectors;

public class Main {
    static Rubles total(List<Rubles> amounts) {
        Rubles sum = new Rubles(0);
        for (Rubles amount : amounts) {
            sum = sum.plus(amount);
        }
        return sum;
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Контейнеры ===");
        Batter batter = new Batter("Тесто для меню", 500, 400, 3);
        batter.heatTo(190);

        List<BaseDish> menu = new ArrayList<>();
        menu.add(new ClassicPancake("Классический", 80, batter, "мёд", new FastCooking()));
        menu.add(new FilledPancake("С мясом", 120, batter, "фарш", new SlowCooking()));
        menu.add(new ClassicPancake("Сладкий", 90, batter, "варенье", new FastCooking()));

        for (BaseDish dish : menu) {
            System.out.println(dish.describe());
        }

        LinkedList<String> queue = new LinkedList<>(List.of("Иван", "Мария", "Пётр"));
        queue.add("Анна");
        queue.remove("Мария");
        System.out.println("\nОчередь: " + queue);

        TreeMap<String, Rubles> debts = new TreeMap<>();
        debts.put("Мария", new Rubles(5000));
        debts.put("Пётр", new Rubles(12000));
        debts.merge("Иван", new Rubles(3000), Rubles::plus);

        System.out.println("\nДолги:");
        for (Map.Entry<String, Rubles> entry : debts.entrySet()) {
            System.out.println(entry.getKey() + ": " + entry.getValue());
        }

        List<Rubles> prices = List.of(new Rubles(8000), new Rubles(12000), new Rubles(9000));
        System.out.println("\nСумма всех цен: " + total(prices));
        System.out.println("Сумма первых двух: " + total(prices.subList(0, 2)));

        System.out.println("\n=== 2. Stream API + лямбды ===");
        menu.sort(Comparator.comparing(BaseDish::getName));
        System.out.println("После сортировки по имени:");
        menu.forEach(d -> System.out.println(d.getName()));

        Optional<BaseDish> found = menu.stream()
                .filter(d -> d.getName().startsWith("С"))
                .findFirst();
        found.ifPresent(d -> System.out.println("Найдено по префиксу: " + d.describe()));

        Optional<BaseDish> min = menu.stream()
                .min(Comparator.comparing(BaseDish::getName));
        Optional<BaseDish> max = menu.stream()
                .max(Comparator.comparing(BaseDish::getName));
        min.ifPresent(d -> System.out.println("Мин. имя: " + d.getName()));
        max.ifPresent(d -> System.out.println("Макс. имя: " + d.getName()));

        boolean hasSweet = menu.stream()
                .anyMatch(d -> d.getName().contains("лад"));
        System.out.println("Есть сладкое: " + hasSweet);

        List<BaseDish> classic = menu.stream()
                .filter(d -> d instanceof ClassicPancake)
                .collect(Collectors.toList());
        System.out.println("Классических: " + classic.size());

        List<String> longNames = menu.stream()
                .filter(d -> d.getName().length() > 8)
                .map(BaseDish::getName)
                .collect(Collectors.toList());
        System.out.println("Длинные имена: " + longNames);

        List<String> temp = new ArrayList<>(List.of("a", "bb", "ccc", "dddd"));
        temp.removeIf(s -> s.length() <= 2);
        System.out.println("После removeIf: " + temp);

        System.out.println("\n=== 3. Payment (sealed interface) ===");
        List<Payment> payments = List.of(
                new Cash(new Rubles(8000)),
                new Card(new Rubles(12000), "1234"),
                new Waiver("сотрудник")
        );

        for (Payment payment : payments) {
            switch (payment) {
                case Cash c -> System.out.println("Наличными " + c.amount());
                case Card c -> System.out.println("Картой *" + c.lastDigits() + " " + c.amount());
                case Waiver w -> System.out.println("Списано: " + w.reason());
            }
        }

        System.out.println("\n=== 4. Захват переменных (Java: effectively final) ===");
        final int limit = 5; // Java: лямбда захватывает только effectively final
        List<Order> orders = List.of(
                new Order("Иван", "Классический", 3, false, new Rubles(8000)),
                new Order("Мария", "С мясом", 12, false, new Rubles(12000)),
                new Order("Пётр", "Сладкий", 7, true, new Rubles(9000))
        );

        long countValue = orders.stream()
                .filter(o -> o.waitMinutes() > limit)
                .count();
        System.out.println("По значению (limit=5): " + countValue);

        // limit = 10; // нельзя: переменная должна быть effectively final
        System.out.println("(в Java переменную limit нельзя изменить после создания лямбды)");

        System.out.println("\n=== 5. OrderRegistry (метод класса) ===");
        OrderRegistry registry = new OrderRegistry();
        for (Order order : orders) {
            registry.add(order);
        }
        System.out.println("Долго ждут (>5 мин): " + registry.countLongWaiting());

        System.out.println("\n=== 6. Function в поле ===");
        FineCalculator calc = new FineCalculator(minutes -> new Rubles(1000 * minutes));
        System.out.println("Штраф 8 мин: " + calc.fineFor(8));
        calc.setPolicy(minutes -> new Rubles(500 * minutes));
        System.out.println("Новый штраф 8 мин: " + calc.fineFor(8));

        System.out.println("\n=== 7. Обобщённый метод (аналог обобщённой лямбды) ===");
        printAll(prices);
        printAll(queue);

        System.out.println("\n=== Программа завершена ===");
    }

    static <T> void printAll(Iterable<T> container) {
        for (T item : container) {
            System.out.print(item + "; ");
        }
        System.out.println();
    }
}