package kitchen;

import java.util.function.IntFunction;

public class FineCalculator {
    private IntFunction<Rubles> policy;

    public FineCalculator(IntFunction<Rubles> policy) {
        this.policy = policy;
    }

    public void setPolicy(IntFunction<Rubles> policy) {
        this.policy = policy;
    }

    public Rubles fineFor(int minutes) {
        return policy.apply(minutes);
    }
}