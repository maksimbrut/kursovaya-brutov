package kitchen;

public interface Orderable {
    void order(String guest);
    void serve();
    boolean isReadyToOrder();
}