package kitchen;

public record Card(Rubles amount, String lastDigits) implements Payment {}