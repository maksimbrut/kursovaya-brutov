package kitchen;

public class ClassicPancake extends BaseDish {
    private final String topping;

    public ClassicPancake(String name, double price, Batter batter, String topping) {
        super(name, price, batter);
        this.topping = topping;
        System.out.println("ClassicPancake(): " + name);
    }

    public ClassicPancake(ClassicPancake other) {
        super(other);
        this.topping = other.topping;
        System.out.println("ClassicPancake(copy, deep): " + getName());
    }

    @Override
    public int getCookingTimeMinutes() {
        return 3;
    }

    @Override
    public String describe() {
        return super.describe() + ", топпинг: " + topping;
    }

    @Override
    public BaseDish clone() {
        return new ClassicPancake(this);
    }
}