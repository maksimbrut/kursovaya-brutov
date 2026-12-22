package kitchen;

public class Batter {
    private final String name;
    private final Ingredient flour;
    private final Ingredient milk;
    private final Ingredient eggs;
    private double temperatureC;

    public Batter(String name, double flourG, double milkMl, double eggsCount) {
        this.name = name;
        this.flour = new Ingredient("Мука", flourG, "г");
        this.milk = new Ingredient("Молоко", milkMl, "мл");
        this.eggs = new Ingredient("Яйца", eggsCount, "шт");
        this.temperatureC = 20.0;
        System.out.println("[Batter] Создано тесто: " + name);
    }

    public Batter() {
        this("тесто по умолчанию", 0, 0, 0);
    }

    public void mix() {
        System.out.println("[Batter] Перемешиваем тесто: " + name + "...");
    }

    public void heatTo(double tempC) {
        if (tempC < 0 || tempC > 300) {
            System.out.println("[Batter] Ошибка: некорректная температура " + tempC + " °C");
            return;
        }
        this.temperatureC = tempC;
        System.out.println("[Batter] Тесто нагрето до " + temperatureC + " °C");
    }

    public boolean canCookPancake() {
        return milk.getAmount() >= 50.0 && temperatureC >= 180.0;
    }

    public void useForOnePancake() {
        if (!canCookPancake()) {
            System.out.println("[Batter] Нельзя жарить: мало молока или низкая температура");
            return;
        }
        milk.consume(50.0);
        flour.consume(30.0);
        System.out.println("[Batter] Израсходовано тесто на один блин");
    }

    public String getName() { return name; }
    public double getMilkAmount() { return milk.getAmount(); }

    @Override
    public String toString() {
        return "Тесто '" + name + "': молоко " + milk.getAmount() + " мл, t=" + temperatureC + "°C";
    }
        // Глубокая копия: создаём новый объект Batter с собственными Ingredient
    public Batter copy() {
        Batter clone = new Batter(name, flour.getAmount(), milk.getAmount(), eggs.getAmount());
        clone.temperatureC = this.temperatureC;
        return clone;
    }
}