/* Main program */ 
class Main
{
    private static String[] debugArgs;
    public static void main(String args[]) {
	int serverPort = 0;
	System.out.println("Bringing window up");
	Graph it = new Graph(serverPort, debugArgs);
    }
}
