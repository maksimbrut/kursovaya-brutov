import kitchen.*;
import java.util.ArrayList;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 0. Функционал ЛР3 (Batter, BlinnayaAutomat) ===");
        Batter batter = new Batter("Тесто для меню", 500, 400, 3);
        batter.heatTo(190);
        BlinnayaAutomat automat = new BlinnayaAutomat("A-01", batter);
        automat.diagnose();
        automat.cookPancake();
        System.out.println("--- Блок ЛР3 завершён ---\n");

        System.out.println("=== 1. Создание и полиморфизм ===");
        Batter sharedBatter = new Batter("Общее тесто", 500, 400, 3);
        sharedBatter.heatTo(190);

        List<BaseDish> menu = new ArrayList<>();
        menu.add(new ClassicPancake("Блин обычный", 70, sharedBatter, "масло"));
        menu.add(new FilledPancake("Блин с мясом", 120, sharedBatter, "фарш"));

        for (BaseDish dish : menu) {
            System.out.println(dish.describe());
        }

        System.out.println("\n=== 2. Ссылки и копии ===");
        ClassicPancake original = new ClassicPancake("Оригинал", 90, sharedBatter, "мёд");
        ClassicPancake refCopy = original; // копия ссылки (тот же объект)
        BaseDish deep = original.clone();  // глубокая копия (свой Batter)

        sharedBatter.useForOnePancake(); // молоко 400 -> 350

        System.out.println("Оригинал: " + original.describe());
        System.out.println("refCopy:  " + refCopy.describe());
        System.out.println("deep:     " + deep.describe());
        System.out.println("original == refCopy: " + (original == refCopy));
        System.out.println("original == deep:    " + (original == deep));

        System.out.println("\n=== 3. equals / hashCode ===");
        System.out.println("original.equals(refCopy): " + original.equals(refCopy));
        System.out.println("original.equals(deep):    " + original.equals(deep));

        System.out.println("\n=== 4. Статические члены ===");
        System.out.println("Инв. номер original: " + original.getInventoryNumber());
        System.out.println("Инв. номер deep:     " + deep.getInventoryNumber());
        System.out.println("Следующий инв. номер: " + BaseDish.nextInventoryNumber());

        System.out.println("\n=== 5. try-with-resources (CookingLog) ===");
        try (CookingLog log = new CookingLog("Смена автомата A-01")) {
            log.write("Начата работа");
            log.write("Пожарено блинов: " + automat.getPancakesCooked());
        }
    }
}