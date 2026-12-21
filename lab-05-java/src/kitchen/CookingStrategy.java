package kitchen;

public interface CookingStrategy {
    int calculateTime(int baseMinutes);
    String getName();
}