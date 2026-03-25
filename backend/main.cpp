import com.sun.net.httpserver.HttpServer;
import com.sun.net.httpserver.HttpHandler;
import com.sun.net.httpserver.HttpExchange;

import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.text.DecimalFormat;

public class PowerServer {

    // Configuration
    static final double VOLTAGE = 230.0;
    static final double CURRENT = 4.5;
    static final double TARIFF = 0.75; // cost per kWh

    static double energy = 0.0;
    static long lastTime = System.currentTimeMillis();

    public static void main(String[] args) throws Exception {
        HttpServer server = HttpServer.create(new InetSocketAddress(8080), 0);
        server.createContext("/api/power", new PowerHandler());
        server.setExecutor(null);
        server.start();

        System.out.println("✅ Power Server running at http://localhost:8080/api/power");
    }

    static class PowerHandler implements HttpHandler {
        @Override
        public void handle(HttpExchange exchange) {
            try {
                long now = System.currentTimeMillis();
                double elapsedSeconds = (now - lastTime) / 1000.0;
                lastTime = now;

                double power = VOLTAGE * CURRENT;
                energy += (power * elapsedSeconds) / 3600000.0;
                double cost = energy * TARIFF;

                DecimalFormat df = new DecimalFormat("0.000");

                String json = "{"
                        + "\"voltage\":" + df.format(VOLTAGE) + ","
                        + "\"current\":" + df.format(CURRENT) + ","
                        + "\"power\":" + df.format(power) + ","
                        + "\"energy\":" + df.format(energy) + ","
                        + "\"cost\":" + df.format(cost)
                        + "}";

                exchange.getResponseHeaders().add("Content-Type", "application/json");
                exchange.sendResponseHeaders(200, json.length());

                OutputStream os = exchange.getResponseBody();
                os.write(json.getBytes());
                os.close();
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }
}
