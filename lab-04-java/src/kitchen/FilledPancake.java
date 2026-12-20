package kitchen;

public final class FilledPancake extends BaseDish { // final — дальше наследоваться нельзя
    private final String filling;

    public FilledPancake(String name, double price, Batter batter, String filling) {
        super(name, price, batter);
        this.filling = filling;
        System.out.println("FilledPancake(): " + name);
    }

    public FilledPancake(FilledPancake other) {
        super(other);
        this.filling = other.filling;
        System.out.println("FilledPancake(copy, deep): " + getName());
    }

    @Override
    public int getCookingTimeMinutes() {
        return 5;
    }

    @Override
    public String describe() {
        return "Фаршированный блин \"" + getName() + "\" с " + filling +
               ", время " + getCookingTimeMinutes() + " мин";
    }

    @Override
    public BaseDish clone() {
        return new FilledPancake(this);
    }
}