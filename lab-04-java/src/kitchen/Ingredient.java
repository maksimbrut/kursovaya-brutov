package kitchen;

public class Ingredient {
    private final String name;
    private double amount;
    private final String unit;

    public Ingredient(String name, double amount, String unit) {
        this.name = name;
        this.amount = amount;
        this.unit = unit;
        System.out.println("[Ingredient] Создан: " + name + " (" + amount + " " + unit + ")");
    }

    public Ingredient() {
        this("неизвестный", 0, "шт");
        System.out.println("[Ingredient] Создан по умолчанию");
    }

    public void add(double amount) {
        if (amount <= 0) {
            System.out.println("[Ingredient] Ошибка: нельзя добавить неположительное количество");
            return;
        }
        this.amount += amount;
    }

    public void consume(double amount) {
        if (amount <= 0 || amount > this.amount) {
            System.out.println("[Ingredient] Ошибка: недостаточно " + name +
                    " (нужно " + amount + ", есть " + this.amount + ")");
            return;
        }
        this.amount -= amount;
        System.out.println("[Ingredient] Израсходовано " + amount + " " + unit + " " + name);
    }

    public String getName() { return name; }
    public double getAmount() { return amount; }
    public String getUnit() { return unit; }

    @Override
    public String toString() {
        return name + ": " + amount + " " + unit;
    }
}