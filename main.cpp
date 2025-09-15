#include <iostream>
#include <vector>
using namespace std;

//Parking Spot
class ParkingSpot {
    private:
    int id_;
    string type_;
    bool isFree_;
    public:
    ParkingSpot(int id, string type) : id_(id), type_(type), isFree_(true) {}
    void setFree(bool isFree) {
        isFree_ = isFree;
    }
    int getId() {
        return id_;
    }
    bool isFree() {
        return isFree_;
    }
    string getType() {
        return type_;
    }
};

class TwoWheelerSpot : public ParkingSpot {
    public:
    TwoWheelerSpot(int id) : ParkingSpot(id, "2W") {}
};
class FourWheelerSpot : public ParkingSpot {
    public:
    FourWheelerSpot(int id) : ParkingSpot(id, "4W") {}
};

//Vehicle
class ParkingTicket;
class Vehicle {
    private:
    string vehicleNum_;
    string type_;
    public:
    Vehicle(string vehicleNum, string type) : vehicleNum_(vehicleNum), type_(type){}
    string getVehicleNum() {
        return vehicleNum_;
    }
    string getType() {
        return type_;
    }
    virtual void assignTicket(ParkingTicket *parkingTicket) = 0;
    virtual ParkingTicket* getAssigndTicket() = 0;
};

class Car : public Vehicle {
    private:
    ParkingTicket *parkingTicket_;
    public:
    Car(string carNum) : Vehicle(carNum, "4W"), parkingTicket_(nullptr) {}
    void assignTicket(ParkingTicket *parkingTicket) override {
        cout << "Assigned Ticket to Car \n";
        parkingTicket_ = parkingTicket;
    };
    ParkingTicket* getAssigndTicket() override {
        return parkingTicket_;
    }
};

class MotorCycle : public Vehicle {
    private:
    ParkingTicket *parkingTicket_;
    public:
    MotorCycle(string motorCycleNum) : Vehicle(motorCycleNum, "2W"), parkingTicket_(nullptr) {}
    void assignTicket(ParkingTicket *parkingTicket) override {
        cout << "Assigned Ticket to Car \n";
        parkingTicket_ = parkingTicket;
    };
    ParkingTicket* getAssigndTicket() override {
        return parkingTicket_;
    }
};

//Payment
enum PaymentStatus {
    PENDING,
    INITIATED,
    PROCESSING,
    SUCCESS,
    FAILURE
};

class Payment {
    private:
    float amount_;
    string dateTime_;
    PaymentStatus paymentStatus_;
    public:
    Payment(float amount, string dateTime) : amount_(amount), dateTime_(dateTime), paymentStatus_(PENDING){}
    float getAmount() {
        return amount_;
    }
    string getDateTime() {
        return dateTime_;
    }
    PaymentStatus getStatus() {
        return paymentStatus_;
    }
    void setPaymentStatus(PaymentStatus paymentStatus) {
        paymentStatus_ = paymentStatus;
    }
    virtual void initiateTransaction() = 0;
};

class CashPayment : public Payment {
    public:
    CashPayment(float amount, string dateTime) : Payment(amount, dateTime) {}
    void initiateTransaction() override {
        cout << "Cash Payment of Rs. " << getAmount() << " Processing \n";
        setPaymentStatus(PROCESSING);
        cout << "Cash Payment of Rs. " << getAmount() << " Success \n";
        setPaymentStatus(SUCCESS);
    }
};

class CrediCardPayment : public Payment {
    public:
    CrediCardPayment(float amount, string dateTime) : Payment(amount, dateTime) {}
    void initiateTransaction() override {
        cout << "Credit Card Payment of Rs. " << getAmount() << " Processing \n";
        setPaymentStatus(PROCESSING);
        cout << "Credit Card Payment of Rs. " << getAmount() << " Success \n";
        setPaymentStatus(SUCCESS);
    }
};

//Parking Ticket
class ParkingTicket {
    private:
    int ticketNum_;
    float amount_;
    string entryDateTime_;
    ParkingSpot* parkingSpot_;
    string exitDateTime_;
    Payment *payment_;
    public:
    ParkingTicket(int ticketNum, string entryDateTime, ParkingSpot* parkingSpot) :
    ticketNum_(ticketNum), entryDateTime_(entryDateTime), parkingSpot_(parkingSpot), amount_(0.0),
    exitDateTime_(""), payment_(nullptr) {}
    int getTicketNum() {
        return ticketNum_;
    }
    float getAmount() {
        return amount_;
    }
    string getEntryDateTime() {
        return entryDateTime_;
    }
    string getExitDateTime() {
        return exitDateTime_;
    }
    Payment* getPaymentInfo() {
        return payment_;
    }
    void setAmount(float amount) {
        amount_ = amount;
    }
    void setExitDateTime(string exitDateTime) {
        exitDateTime_ = exitDateTime;
    }
    void setPayment(Payment* payment) {
        payment_ = payment;
    }
    void display() {
        cout << "Ticket Number: " << ticketNum_ << endl;
        cout << "Amount Paid: " << amount_ << endl;
        cout << "Entry Time: " << entryDateTime_ << endl;
        cout << "Exit Time: " << exitDateTime_ << endl;
        cout << "Assigned Spot: " << parkingSpot_->getType() << " " << parkingSpot_->getId() << endl;
        cout << "Payment Status: " << payment_->getStatus() << endl;
    }
    virtual void calculateTicketPrice() = 0;
};

class CarParkingTicket : public ParkingTicket {
    public:
    CarParkingTicket(int ticketNum, string entryDateTime, ParkingSpot* parkingSpot) :
    ParkingTicket(ticketNum, entryDateTime, parkingSpot) {}
    void calculateTicketPrice() override {
        // calculate price using entry/exit data time and payment method
        //update the amount;
        setAmount(100);
    }
};

class MotorCycleParkingTicket : public ParkingTicket {
    public:
    MotorCycleParkingTicket(int ticketNum, string entryDateTime, ParkingSpot* parkingSpot) :
    ParkingTicket(ticketNum, entryDateTime, parkingSpot) {}
    void calculateTicketPrice() override {
        // calculate price using entry/exit data time and payment method
        //update the amount;
        setAmount(20);
    }
};

//Parking Lot
class ParkingLot {
    private:
    string name_;
    string address_;
    vector<ParkingSpot*> spotlist_;
    public:
    ParkingLot(string name, string address) : name_(name), address_(address) {}
    void addSpot(ParkingSpot* spot) {
        spotlist_.push_back(spot);
    }
    ParkingSpot* getParkingSpot(string type) {
        for(int i=0; i<spotlist_.size(); i++) {
            if(spotlist_[i]->getType() == type && spotlist_[i]->isFree()) {
                spotlist_[i]->setFree(false);
                return spotlist_[i];
            }
        }
        cout << "No Spot Available !!! \n";
        return nullptr;
    }
    //remove spot
    //etc
};

int main() {
    ParkingLot parkingLot = ParkingLot("DLF Central Parking", "Sector 18, Noida");
    ParkingSpot* spot1 = new TwoWheelerSpot(1);
    ParkingSpot* spot2 = new FourWheelerSpot(2);
    parkingLot.addSpot(spot1);
    parkingLot.addSpot(spot2);

    Vehicle* motorCycle = new MotorCycle("HR878205");
    ParkingSpot* spot = parkingLot.getParkingSpot(motorCycle->getType());
    ParkingTicket* parkingTicket = new MotorCycleParkingTicket(1, "250912221056", spot);
    motorCycle->assignTicket(parkingTicket);

    parkingTicket->setExitDateTime("250912231134");
    parkingTicket->calculateTicketPrice();
    Payment* payment = new CrediCardPayment(parkingTicket->getAmount(), parkingTicket->getExitDateTime());
    parkingTicket->setPayment(payment);
    parkingTicket->getPaymentInfo()->initiateTransaction();

    cout << "Processed parking Ticket: \n";
    parkingTicket->display();

    delete spot1;
    delete spot2;
    delete motorCycle;
    delete parkingTicket;
    delete payment;

    return 0;
}