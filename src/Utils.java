import java.util.Scanner;

public class Utils {
    public static class GanttEntry {
        public int pid;
        public int startTime;
        public int endTime;
        public GanttEntry(int p, int s, int e) { pid = p; startTime = s; endTime = e; }
    }

    public static class DisplayUtils {
        private static final Scanner scanner = new Scanner(System.in);

        public static void displayBanner() {
            System.out.println();
            System.out.println("===================================================================");
            System.out.println("                                                                   ");
            System.out.println("           CPU SCHEDULING ALGORITHM SIMULATOR                      ");
            System.out.println("                  By: Rishabh Paliwal                              ");
            System.out.println("                                                                   ");
            System.out.println("===================================================================\n");
        }

        public static void pause() {
            System.out.print("\nPress Enter to continue...");
            try { System.in.read(); } catch (Exception e) { /* ignore */ }
        }

        public static void clearScreen() {
            System.out.println();
            System.out.println();
        }
    }
}
