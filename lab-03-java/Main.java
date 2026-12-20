import kitchen.*;
import java.lang.ref.WeakReference;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Композиция + правило ===");
        Batter batter = new Batter("Основное тесто", 500, 400, 3);
        batter.mix();
        batter.heatTo(190);
        batter.useForOnePancake();
        batter.heatTo(100);
        batter.useForOnePancake();

        System.out.println("\n=== 2. Ссылки и копии ===");
        Batter first = new Batter("Ссылочное тесто", 200, 150, 1);
        Batter second = first;
        second.heatTo(185);
        System.out.println("Через first:  " + first);
        System.out.println("Через second: " + second);
        System.out.println("Это один объект? " + (first == second));

        System.out.println("\n=== 3. Агрегация ===");
        Batter external = new Batter("Внешнее тесто", 300, 250, 2);
        external.heatTo(185);
        BlinnayaAutomat automat = new BlinnayaAutomat("A-01", external);
        automat.diagnose();
        automat.cookPancake();
        automat.cookPancake();
        external.heatTo(100);
        automat.cookPancake();

        System.out.println("\n=== 4. Освобождение ресурса (try-with-resources) ===");
        try (CookingLog log = new CookingLog("Смена автомата A-01")) {
            log.write("Начата работа");
            log.write("Пожарено блинов: " + automat.getPancakesCooked());
        }

        System.out.println("\n=== 5. Сборщик мусора (WeakReference) ===");
        Batter temp = new Batter("Временное тесто", 100, 80, 1);
        WeakReference<Batter> watcher = new WeakReference<>(temp);
        System.out.println("Объект жив до обнуления: " + (watcher.get() != null));
        temp = null;
        System.gc();
        System.out.println("Объект жив после GC: " + (watcher.get() != null));

        System.out.println("\n=== Программа завершена ===");
    }
}