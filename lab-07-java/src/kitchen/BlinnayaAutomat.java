package kitchen;

public class BlinnayaAutomat {
    private final String id;
    private Batter batter;
    private int pancakesCooked;

    public BlinnayaAutomat(String id, Batter batter) {
        this.id = id;
        this.batter = batter;
        this.pancakesCooked = 0;
        System.out.println("[Automat] Создан автомат " + id);
    }

    public void cookPancake() {
        if (batter == null) {
            System.out.println("[Automat] Нет теста в автомате");
            return;
        }
        if (!batter.canCookPancake()) {
            System.out.println("[Automat] " + id + ": невозможно пожарить блин (нарушено правило)");
            return;
        }
        batter.useForOnePancake();
        pancakesCooked++;
        System.out.println("[Automat] " + id + " пожарил блин. Всего: " + pancakesCooked);
    }

    public void diagnose() {
        System.out.print("[Automat] Диагностика " + id + ": ");
        if (batter == null) {
            System.out.println("тесто не подключено");
            return;
        }
        System.out.println("тесто '" + batter.getName() + "', молока " +
                batter.getMilkAmount() + " мл, готовность: " +
                (batter.canCookPancake() ? "да" : "нет"));
    }

    public void setBatter(Batter batter) {
        this.batter = batter;
    }

    public int getPancakesCooked() { return pancakesCooked; }

    @Override
    public String toString() {
        return "Автомат " + id + ", блинов: " + pancakesCooked;
    }
}