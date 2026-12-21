package kitchen;

public class Percent {
    public static <T extends Number> double percent(T part, T whole) {
        if (whole.doubleValue() == 0) {
            throw new IllegalArgumentException("whole == 0");
        }
        return 100.0 * part.doubleValue() / whole.doubleValue();
    }
}