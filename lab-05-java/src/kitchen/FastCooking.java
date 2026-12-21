package kitchen;

public class FastCooking implements CookingStrategy {
    @Override
    public int calculateTime(int baseMinutes) {
        return baseMinutes / 2;
    }

    @Override
    public String getName() {
        return "быстрая";
    }
}