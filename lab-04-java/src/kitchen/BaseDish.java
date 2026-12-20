package kitchen;

public abstract class BaseDish {
    private static int lastNumber = 0;
    private final int inventoryNumber;
    private final String name;
    private double basePrice;
    private Batter batter; // агрегация: блюдо использует тесто

    protected BaseDish(String name, double basePrice, Batter batter) {
        this.inventoryNumber = nextInventoryNumber();
        this.name = name;
        this.basePrice = basePrice;
        this.batter = batter;
        System.out.println("BaseDish(): " + name + " (#" + inventoryNumber + ")");
    }

    // конструктор копирования (глубокая копия)
    protected BaseDish(BaseDish other) {
        this.inventoryNumber = nextInventoryNumber();
        this.name = other.name;
        this.basePrice = other.basePrice;
        this.batter = other.batter == null ? null : other.batter.copy();
        System.out.println("BaseDish(copy, deep): " + name + " (#" + inventoryNumber + ")");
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

    public String getName() { return name; }
    public int getInventoryNumber() { return inventoryNumber; }
    public Batter getBatter() { return batter; }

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