package kitchen;

public class SlowCooking implements CookingStrategy {
    @Override
    public int calculateTime(int baseMinutes) {
        return baseMinutes * 2;
    }

    @Override
    public String getName() {
        return "медленная";
    }
}