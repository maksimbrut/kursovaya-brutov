package kitchen;

public final class FilledPancake extends BaseDish implements Orderable {
    private final String filling;
    private CookingStrategy strategy;

    public FilledPancake(String name, double price, Batter batter,
                         String filling, CookingStrategy strategy) {
        super(name, price, batter);
        this.filling = filling;
        this.strategy = strategy;
        System.out.println("FilledPancake(): " + name);
    }

    @Override
    public int getCookingTimeMinutes() {
        int base = 5;
        return strategy == null ? base : strategy.calculateTime(base);
    }

    @Override
    public String describe() {
        return "Фаршированный блин \"" + getName() + "\" с " + filling +
               ", время " + getCookingTimeMinutes() + " мин, стратегия: " +
               (strategy == null ? "нет" : strategy.getName());
    }

    @Override
    public BaseDish clone() {
        return new FilledPancake(getName(), getBasePrice(), getBatter(), filling, strategy);
    }

    @Override
    public void order(String guest) {
        if (!isReadyToOrder()) {
            throw new CookingRuleViolation("Нельзя заказать: блюдо не готово");
        }
        ordered = true;
        System.out.println("Заказан блин \"" + getName() + "\" для " + guest);
    }

    @Override
    public void serve() {
        if (!ordered) {
            throw new CookingRuleViolation("Нельзя подать: блюдо не заказано");
        }
        System.out.println("Подан блин \"" + getName() + "\"");
        ordered = false;
    }

    @Override
    public boolean isReadyToOrder() {
        return strategy != null && getBatter() != null && getBatter().canCookPancake();
    }

    public void setStrategy(CookingStrategy strategy) {
        this.strategy = strategy;
    }
}