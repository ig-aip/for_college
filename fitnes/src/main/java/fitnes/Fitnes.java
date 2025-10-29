package fitnes;

public class Fitnes {
    int swimpoolCount = 0;
    int swimpoolCapacity =  10;
    Users[] swimpool = new Users[swimpoolCapacity];

    int gymCount = 0;
    int gymCapacity =  10;
    Users[] gym = new Users[gymCapacity];

    int groupExcersizeCount = 0;
    int groupExcersizeCapacity =  10;
    Users[] groupExcersize = new Users[groupExcersizeCapacity];




    void allocateSwimpool(){
        Users[] tmp = new Users[swimpoolCapacity];
        swimpoolCapacity = swimpoolCapacity * 2;
        tmp = swimpool;
        swimpool = new Users[swimpoolCapacity];
        System.arraycopy(tmp,0,swimpool, 0, swimpoolCount);
    }
}
