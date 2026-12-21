package kitchen;

public abstract class BaseDish implements Comparable<BaseDish> {
    private static int lastNumber = 0;
    private final int inventoryNumber;
    private final String name;
    private double basePrice;
    private Batter batter;
    protected boolean ordered = false;

    protected BaseDish(String name, double basePrice, Batter batter) {
        this.inventoryNumber = nextInventoryNumber();
        this.name = name;
        this.basePrice = basePrice;
        this.batter = batter;
        System.out.println("BaseDish(): " + name + " (#" + inventoryNumber + ")");
    }

    public static int nextInventoryNumber() {
        return ++lastNumber;
    }

    public abstract int getCookingTimeMinutes();
    public abstract BaseDish clone();

    public String describe() {
        String batterInfo = batter == null
                ? "без теста"
                : "тесто '" + batter.getName() + "', молоко " + batter.getMilkAmount() + " мл";
        return header() + ", " + batterInfo + ", время " + getCookingTimeMinutes() +
               " мин, цена " + (int) basePrice + " руб.";
    }

    protected String header() {
        return name + " [инв. " + inventoryNumber + "]";
    }

    // Раннее связывание в Java: final-метод нельзя переопределить
    public final String getKindFinal() {
        return "блюдо";
    }

    public void tryCook() {
        if (batter == null) {
            throw new CookingRuleViolation("Нет теста для блюда \"" + name + "\"");
        }
        if (!batter.canCookPancake()) {
            throw new CookingRuleViolation(
                    "Нарушено правило: мало молока или низкая температура для \"" + name + "\"");
        }
        if (getCookingTimeMinutes() > 10) {
            throw new CookingRuleViolation("Слишком долгое время готовки для \"" + name + "\"");
        }
        System.out.println("Жарим \"" + name + "\"...");
    }

    public String getName() { return name; }
    public double getBasePrice() { return basePrice; }
    public int getInventoryNumber() { return inventoryNumber; }
    public Batter getBatter() { return batter; }

    @Override
    public int compareTo(BaseDish other) {
        return this.name.compareTo(other.name);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof BaseDish other)) return false;
        return inventoryNumber == other.inventoryNumber;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(inventoryNumber);
    }
}