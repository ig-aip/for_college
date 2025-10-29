package fitnes;

public class Users {
    String name;
    String secondName;
    int year_of_born;
    FitnesZone abon;

    Users(String _name, String _secondName, int _year_of_born){
        name = _name;
        secondName = _secondName;
        year_of_born = _year_of_born;
    }

    String getStringInfo(){
        String str = "Name: " + name + ", SecondName: " + secondName + ", Born in: " + year_of_born + ". ";
        return "Name: " + name + ", SecondName: " + secondName + ", Born in: " + year_of_born + ". ";
    }

    FitnesZone getAbon(){
        return abon;
    }

    boolean condition(String _name, String _seconName, int _year_of_born){
        if(name.equals(_name) &&  secondName.equals(_seconName) && year_of_born == _year_of_born){
            return true;
        }else{
            return false;
        }
    }

    void setAbon(FitnesZone _abon){
        abon = _abon;
    }
}
