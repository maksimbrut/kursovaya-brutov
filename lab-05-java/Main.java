import kitchen.*;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static void processOrder(Orderable item, String guest) {
        if (item.isReadyToOrder()) {
            item.order(guest);
            item.serve();
        } else {
            System.out.println("Нельзя обработать заказ");
        }
    }

    public static void main(String[] args) {
        System.out.println("=== 0. Функционал ЛР3 (Batter, BlinnayaAutomat) ===");
        Batter batter = new Batter("Тесто для меню", 500, 400, 3);
        batter.heatTo(190);
        BlinnayaAutomat automat = new BlinnayaAutomat("A-01", batter);
        automat.diagnose();
        automat.cookPancake();
        System.out.println("--- Блок ЛР3 завершён ---\n");

        System.out.println("=== 1. Интерфейс + множественное наследование ===");
        Batter orderBatter = new Batter("Тесто для заказов", 500, 400, 3);
        orderBatter.heatTo(190);

        ClassicPancake classic = new ClassicPancake(
                "Классический", 80, orderBatter, "мёд", new FastCooking());
        FilledPancake filled = new FilledPancake(
                "Фаршированный", 120, orderBatter, "фарш", new SlowCooking());

        processOrder(classic, "Иван");
        processOrder(filled, "Мария");
        System.out.println("--- Блок заказов завершён ---\n");

        System.out.println("=== 2. Раннее и позднее связывание ===");
        Batter bindBatter = new Batter("Тесто для связывания", 500, 400, 3);
        bindBatter.heatTo(190);

        BaseDish baseDish = new ClassicPancake(
                "Тест", 70, bindBatter, "масло", new SlowCooking());

        System.out.println("getKindFinal() через BaseDish: " + baseDish.getKindFinal());
        System.out.println("describe() через BaseDish: " + baseDish.describe());
        System.out.println("--- Блок связывания завершён ---\n");

        System.out.println("=== 3. instanceof ===");
        if (baseDish instanceof Orderable orderable) {
            System.out.println("Объект реализует Orderable");
            orderable.order("Мария");
            orderable.serve();
        } else {
            System.out.println("Объект НЕ реализует Orderable");
        }
        System.out.println("--- Блок instanceof завершён ---\n");

        System.out.println("=== 4. Динамическое конфигурирование ===");
        Batter configBatter = new Batter("Тесто для конфигурирования", 500, 400, 3);
        configBatter.heatTo(190);

        ClassicPancake configured = new ClassicPancake(
                "Конфигурируемый", 90, configBatter, "сгущёнка", new FastCooking());
        System.out.println("Время (быстрая): " + configured.getCookingTimeMinutes() + " мин");
        configured.setStrategy(new SlowCooking());
        System.out.println("Время (медленная): " + configured.getCookingTimeMinutes() + " мин");
        System.out.println("--- Блок конфигурирования завершён ---\n");

        System.out.println("=== 5. Исключения + finally ===");
        try {
            Batter badBatter = new Batter("Плохое тесто", 100, 20, 1);
            badBatter.heatTo(100);
            ClassicPancake bad = new ClassicPancake(
                    "Плохой", 50, badBatter, "ничего", new SlowCooking());
            bad.tryCook();
        } catch (CookingRuleViolation e) {
            System.out.println("Перехвачено правило: " + e.getMessage());
        } catch (RuntimeException e) {
            System.out.println("Другая ошибка: " + e.getMessage());
        } finally {
            System.out.println("Попытка обработки заказа завершена (finally)");
        }

        try {
            Batter goodBatter = new Batter("Хорошее тесто", 500, 400, 3);
            goodBatter.heatTo(190);
            ClassicPancake good = new ClassicPancake(
                    "Хороший", 85, goodBatter, "варенье", new FastCooking());
            good.tryCook();
            good.order("Анна");
            good.serve();
        } catch (CookingRuleViolation e) {
            System.out.println("Ошибка: " + e.getMessage());
        } finally {
            System.out.println("Успешная попытка завершена (finally)");
        }

        System.out.println("\n=== 6. Comparable (сортировка) ===");
        List<BaseDish> dishes = new ArrayList<>();
        dishes.add(new ClassicPancake("Блин обычный", 70, bindBatter, "масло", new FastCooking()));
        dishes.add(new FilledPancake("Блин с мясом", 120, bindBatter, "фарш", new SlowCooking()));
        dishes.add(new ClassicPancake("Блин с мёдом", 90, bindBatter, "мёд", new FastCooking()));

        Collections.sort(dishes);
        for (BaseDish dish : dishes) {
            System.out.println(dish.getName() + " — " + dish.getCookingTimeMinutes() + " мин");
        }

        System.out.println("\n=== Программа завершена ===");
    }
}