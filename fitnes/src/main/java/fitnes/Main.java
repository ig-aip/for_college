package fitnes;

import java.sql.Timestamp;
import java.time.LocalTime;

public class Main {
    public static void main(String[] args) {
        Aboniment aboniment = new Aboniment(FitnesZone.ABONIMENT_DAY, LocalTime.of(10, 52), LocalTime.of(15, 42));
        Users us1 = new Users("Ifoe", "Babie", 2007);
        Users us2 = new Users("Ifodse", "Babie", 2007);
        Users us3 = new Users("If", "dg", 20207);
        Users us4 = new Users("afg", "dgg", 2007);


        aboniment.addUser(us1);
        aboniment.addUser(us2);
        aboniment.addUser(us3);
        aboniment.addUser(us4);

        aboniment.viewUsers();
        aboniment.deleteUser("Ifodse", "Babie", 2007);
        aboniment.viewUsers();
    }
}
