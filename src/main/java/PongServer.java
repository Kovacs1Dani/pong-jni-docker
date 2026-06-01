import org.java_websocket.server.WebSocketServer;
import org.java_websocket.WebSocket;
import org.java_websocket.handshake.ClientHandshake;

import java.net.InetSocketAddress;

public class PongServer extends WebSocketServer {

    private PongJNI engine;
    private float[] gameState;
    private boolean isRunning = false;

    public PongServer(InetSocketAddress address) {
        super(address);
        engine = new PongJNI();
        // Index: [0]ball_x, [1]ball_y, [2]ball_dx, [3]ball_dy, [4]pad1_y, [5]pad2_y, [6]score1, [7]score2, [8]width, [9]height
        gameState = new float[]{400f, 300f, -3f, 3f, 250f, 250f, 0f, 0f, 800f, 600f};
    }

    @Override
    public void onOpen(WebSocket conn, ClientHandshake handshake) {
        System.out.println("Browser connected: " + conn.getRemoteSocketAddress());
        if (!isRunning) {
            startGameLoop();
        }
    }

    @Override
    public void onClose(WebSocket conn, int code, String reason, boolean remote) {
        System.out.println("Browser disconnected.");
    }

    @Override
    public void onMessage(WebSocket conn, String message) {
        float speed = 4.0f;
        if (message.equals("P1_UP")) gameState[4] = Math.max(0, gameState[4] - speed);
        if (message.equals("P1_DOWN")) gameState[4] = Math.min(600 - 50, gameState[4] + speed);
        if (message.equals("P2_UP")) gameState[5] = Math.max(0, gameState[5] - speed);
        if (message.equals("P2_DOWN")) gameState[5] = Math.min(600 - 50, gameState[5] + speed);
    }

    @Override
    public void onError(WebSocket conn, Exception ex) {
        ex.printStackTrace();
    }

    @Override
    public void onStart() {
        System.out.println("WebSocket Server successfully started on port: " + getPort());
    }

    private void startGameLoop() {
        isRunning = true;
        new Thread(() -> {
            while (isRunning) {
                try {
                    // 1. Pass the array to the C Engine to do the math
                    engine.updatePhysics(gameState);

                    // 2. Format the essential coordinates into a CSV string
                    String stateStr = String.format("%f,%f,%f,%f,%d,%d",
                            gameState[0], gameState[1], // Ball X, Y
                            gameState[4], gameState[5], // Paddles Y
                            (int)gameState[6], (int)gameState[7]); // Scores

                    // 3. Blast the coordinates to the browser
                    broadcast(stateStr);

                    // 4. Lock the game to ~60 FPS (1000 milliseconds / 60 = ~16ms)
                    Thread.sleep(16);
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
            }
        }).start();
    }

    public static void main(String[] args) {
        // 0.0.0.0 allows connections from both localhost and later Docker
        PongServer server = new PongServer(new InetSocketAddress("0.0.0.0", 8080));
        server.start();
    }
}
