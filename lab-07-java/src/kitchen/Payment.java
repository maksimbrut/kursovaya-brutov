package kitchen;

public sealed interface Payment permits Cash, Card, Waiver {}