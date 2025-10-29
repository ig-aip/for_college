package fitnes;

import java.sql.Timestamp;
import java.time.LocalTime;

public class Aboniment {
    int usersCapacity = 1;
    int userCount = 0;
    Users[] users = new Users[usersCapacity];
    FitnesZone abonimentType;
    LocalTime start;
    LocalTime end;

    public Aboniment(FitnesZone abonimentType, LocalTime start, LocalTime end) {
        this.abonimentType = abonimentType;
        this.start = start;
        this.end = end;
    }

    Users[] getUsers(){
        return users;
    }

    void viewUsers(){
        String abon = "";
        if(abonimentType == FitnesZone.ABONIMENT_DAY){ abon = "day time aboniment"; }
        if(abonimentType == FitnesZone.ABONIMENT_ONCE){ abon = "once aboniment"; }
        if(abonimentType == FitnesZone.ABONIMENT_FULL){ abon = "full aboniment"; }
        System.out.println("All of" + abon +" list: ");
        for(int i = 0; i < userCount; ++i){
            System.out.println(users[i].getStringInfo());
        }
    }

    void allocateWithNewCapacityt(){
        Users[] tmp = new Users[usersCapacity];
        usersCapacity = usersCapacity * 2;
        tmp = users;
        users = new Users[usersCapacity];
        System.arraycopy(tmp,0,users, 0, userCount);
    }

    void addUser(Users us){
        if(userCount >= usersCapacity){
            allocateWithNewCapacityt();
        }
        us.setAbon(abonimentType);
        users[userCount] = us;
        ++userCount;
    }

    Users deleteUser(String name, String secondName, int year_of_born){
        for(int i = 0; i < userCount; ++i){
            if (users[i].condition(name, secondName, year_of_born)){
                if(i == userCount){
                    --userCount;
                    users[i] = null;
                    return users[i];
                }

                Users[] tmp = new Users[usersCapacity];
                System.arraycopy(users, 0, tmp , 0, i);
                System.arraycopy(users, i + 1, tmp, i, userCount - (i + 1));
                --userCount;
                users = tmp;
                return tmp[i];


            }
        }
        return null;
    }

    Users selectUser(String name, String secondName, int year_of_born){
        for(int i =0; i < userCount; ++i){
            if(users[i].condition(name, secondName, year_of_born)){
                return users[i];
            }
        }
        return null;
    }
}
