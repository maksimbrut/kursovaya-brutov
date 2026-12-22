package kitchen;

public class ClassicPancake extends BaseDish implements Orderable {
    private final String topping;
    private CookingStrategy strategy;

    public ClassicPancake(String name, double price, Batter batter,
                          String topping, CookingStrategy strategy) {
        super(name, price, batter);
        this.topping = topping;
        this.strategy = strategy;
        System.out.println("ClassicPancake(): " + name);
    }

    @Override
    public int getCookingTimeMinutes() {
        int base = 3;
        return strategy == null ? base : strategy.calculateTime(base);
    }

    @Override
    public String describe() {
        return super.describe() + ", топпинг: " + topping +
               ", стратегия: " + (strategy == null ? "нет" : strategy.getName());
    }

    @Override
    public BaseDish clone() {
        return new ClassicPancake(getName(), getBasePrice(), getBatter(), topping, strategy);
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