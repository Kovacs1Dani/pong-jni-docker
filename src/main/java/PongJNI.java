public class PongJNI {

    static {
        System.loadLibrary("pongengine");
    }

    public native void updatePhysics(float[] gameStateArray);;

    public static void main(String[] args) {
        PongJNI pong = new PongJNI();

        float[] gameState = {400.0f, 300.0f, 5.0f, 250.0f, 250.0f, 0f, 0f, 800.0f, 600.0f };

        System.out.println("Before C Engine:");
        System.out.println("Ball X: " + gameState[0] + " | Ball Y: " + gameState[1]);

        //we pass it to C here!
        pong.updatePhysics(gameState);

        System.out.println("\n After 1 Frame in C Engine");
        System.out.println("Ball X: " + gameState[0] + " | Ball Y: " + gameState[1]);
    }
}
