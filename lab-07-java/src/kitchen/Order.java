package kitchen;

public record Order(String guest, String dishName, int waitMinutes,
                    boolean served, Rubles price) {}