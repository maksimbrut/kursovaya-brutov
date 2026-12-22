package kitchen;

public record Rubles(long kopecks) implements Comparable<Rubles> {
    public static Rubles of(long rubles) {
        return new Rubles(rubles * 100);
    }

    public Rubles plus(Rubles other) {
        return new Rubles(kopecks + other.kopecks);
    }

    public Rubles times(int count) {
        return new Rubles(kopecks * count);
    }

    @Override
    public int compareTo(Rubles other) {
        return Long.compare(kopecks, other.kopecks);
    }

    @Override
    public String toString() {
        return String.format("%d,%02d руб.", kopecks / 100, kopecks % 100);
    }
}