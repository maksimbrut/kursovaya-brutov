package kitchen;

public class CookingRuleViolation extends RuntimeException {
    public CookingRuleViolation(String message) {
        super(message);
    }
}