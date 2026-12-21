import kitchen.*;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static BaseDish find(List<BaseDish> menu, String name) {
        for (BaseDish dish : menu) {
            if (dish.getName().equals(name)) return dish;
        }
        return null;
    }

    static BaseDish find(List<BaseDish> menu, int inventoryNumber) {
        for (BaseDish dish : menu) {
            if (dish.getInventoryNumber() == inventoryNumber) return dish;
        }
        return null;
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Перегрузка методов ===");
        Batter batter = new Batter("Тесто для меню", 500, 400, 3);
        batter.heatTo(190);

        List<BaseDish> menu = new ArrayList<>();
        menu.add(new ClassicPancake("Классический", 80, batter, "мёд", new FastCooking()));
        menu.add(new FilledPancake("С мясом", 120, batter, "фарш", new SlowCooking()));

        BaseDish foundByName = find(menu, "Классический");
        BaseDish foundByNumber = find(menu, 1);
        if (foundByName != null) {
            System.out.println("Найден по имени: " + foundByName.describe());
        }
        if (foundByNumber != null) {
            System.out.println("Найден по номеру: " + foundByNumber.describe());
        }

        System.out.println("\n=== 2. Операции над Rubles ===");
        Rubles price = Rubles.of(80);
        Rubles total = price.times(3).plus(new Rubles(1550));
        System.out.println("Итого: " + total);
        System.out.println("price < total: " + (price.compareTo(total) < 0));
        System.out.println("price == Rubles.of(80): " + price.equals(Rubles.of(80)));

        System.out.println("\n=== 3. Шаблонная функция (Percent) ===");
        System.out.println(Percent.percent(3, 12) + "%");
        System.out.println(Percent.percent(1.5, 6.0) + "%");

        System.out.println("\n=== 4. Шаблонный класс (Catalog) ===");
        Catalog<ClassicPancake> classics = new Catalog<>("Классические");
        classics.add(new ClassicPancake("Обычный", 70, batter, "масло", new FastCooking()));
        classics.add(new ClassicPancake("Сладкий", 90, batter, "варенье", new FastCooking()));

        System.out.println("Готовых: " + classics.countReady() + " из " + classics.size());
        System.out.println(classics.get(0).describe());

        Catalog<Orderable> all = new Catalog<>("Все заказы");
        all.takeAll(classics);
        System.out.println("После takeAll: all=" + all.size() + ", classics=" + classics.size());

        System.out.println("\n=== 5. Comparable (сортировка) ===");
        List<BaseDish> dishes = new ArrayList<>();
        dishes.add(new ClassicPancake("Блин обычный", 70, batter, "масло", new FastCooking()));
        dishes.add(new FilledPancake("Блин с мясом", 120, batter, "фарш", new SlowCooking()));
        dishes.add(new ClassicPancake("Блин с мёдом", 90, batter, "мёд", new FastCooking()));
        Collections.sort(dishes);
        for (BaseDish dish : dishes) {
            System.out.println(dish.getName() + " — " + dish.getCookingTimeMinutes() + " мин");
        }
    }
}