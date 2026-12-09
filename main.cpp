#include <iostream>
using namespace std;
class Room
{
private:
    int room_no;
    string room_type;
    int price_per_night;
    bool availability_status;

public:
    Room(int no, string type, int price, bool status)
        : room_type(type), availability_status(status)
    {
        if (no > 0)
        {
            this->room_no = no;
        }
        else
        {
            cout << "You entered invalid room number!!!" << endl;
            this->room_no = -1;
        }
        if (price >= 0)
        {
            this->price_per_night = price;
        }
        else
        {
            cout << "You entered invalid room price!!!" << endl;
            this->price_per_night = -1;
        }
    }
    void display() const
    {
        cout << "Room no: " << room_no
             << "\nRoom Type: " << room_type
             << "\nPrice per night: " << price_per_night
             << "\nStatus: " 
             <<(availability_status
                     ? "Available"
                     : "Not Available");
    }
    // getter
    int getRoomNo() const
    {
        return room_no;
    }
    string getRoomType() const
    {
        return room_type;
    }
    int getPrice() const
    {
        return price_per_night;
    }
    bool getAvailiblity() const
    {
        return availability_status;
    }

    // setter
    void setRoomNo(int no)
    {
        if (no > 0)
        {
            this->room_no = no;
        }
        else
        {
            cout << "You entered invalid room number!!!" << endl;
            this->room_no = -1;
        }
    }
    void setPrice(int price)
    {
        if (price >= 0)
        {
            this->price_per_night = price;
        }
        else
        {
            cout << "You entered invalid room price!!!" << endl;
            this->price_per_night = -1;
        }
    }
    void setRoomType(string type)
    {
        this->room_type = type;
    }
    void setAvailiablibity(bool available)
    {
        this->availability_status = available;
    }
    bool isAvailable() const
    {
        return availability_status;
    }
    void markBooked()
    {
        availability_status = false;
    }
    void markAvailable()
    {
        availability_status = true;
    }
};

class Guest
{
private:
    int guest_ID;
    string full_nume;
    string phone_number;

public:
    Guest(int id, string name, string no)
        : phone_number(no)
    {
        if (id > 0)
        {
            this->guest_ID = id;
        }
        else
        {
            cout << "You entered invalid id!!!" << endl;
            this->guest_ID = -1;
        }
        if (name.empty())
        {
            cout << "Invalid guest name!!!\n";
            full_nume = "Unknown";
        }
        else
        {
            this->full_nume = name;
        }
    }
    void display() const
    {
        cout << "Guest id: " << guest_ID
             << "\nGuest full name: " << full_nume
             << "\nGuest phone number: " << phone_number
             << endl;
    }
    // getter
    int getGuestID() const
    {
        return guest_ID;
    }
    string getFullName() const
    {
        return full_nume;
    }
    string getNumber() const
    {
        return phone_number;
    }
    // setter
    void setGuestID(int id)
    {
        if (id > 0)
        {
            this->guest_ID = id;
        }
        else
        {
            cout << "You entered invalid id!!!" << endl;
            this->guest_ID = -1;
        }
    }
    void setGuestName(string name)
    {
        this->full_nume = name;
    }
    void setGuestPhone(string no)
    {
        this->phone_number = no;
    }
};
class Reservation
{
private:
    int reservation_ID;
    Guest *guest;
    Room *room;
    int nights;
    double total_cost;
    bool reservation_status;

public:
    Reservation(int id, Guest *g, Room *r, int nights)
        : guest(g), room(r), reservation_status(false)
    {
        this->reservation_ID = id;

        if (nights > 0)
        {
            this->nights = nights;
        }
        else
        {
            cout << "Invalid number of nights!!!\n";
            this->nights = 0;
            ;
        }
    }

    double calculateCost()
    {
        total_cost = room->getPrice() * nights;
        return total_cost;
    }

    void confirmReservation()
    {
        if (room == nullptr || guest == nullptr)
        {
            cout << "Invalid guest or room!!!\n";
            return;
        }
        if (!room->getAvailiblity())
        {
            cout << "Room is already booked!!!\n";
            return;
        }
        if (nights <= 0)
        {
            cout << "Invalid number of nights!!!\n";
            return;
        }
        room->setAvailiablibity(false);
        calculateCost();
        reservation_status = true;

        cout << "Reservation comfirmed successfully!!!\n";
    }

    void cancelReservation()
    {
        if (!reservation_status)
        {
            cout << "Reservation already cancelled!!!\n";
            return;
        }

        room->setAvailiablibity(true);
        reservation_status = false;

        cout << "Reservation cancelled successfully!!!\n";
    }

    void display() const
    {
        cout << "\nReservation Status\n";
        cout << "Reservation ID: " << reservation_ID << endl;
        cout << "Guest ID: " << guest->getGuestID() << endl;
        cout << "Guest Name: " << guest->getFullName() << endl;
        cout << "Room Number: " << room->getRoomNo() << endl;
        cout << "Room Type: " << room->getRoomType() << endl;
        cout << "Nights: " << nights << endl;
        cout << "Total cost: " << total_cost << endl;
        cout << "Status: "
             << (reservation_status ? "Active" : "Cancelled")
             << endl;
    }

    int getReservationID() const
    {
        return reservation_ID;
    }
    bool isActive() const
    {
        return reservation_status;
    }
    int getRoomNo() const
    {
        return room->getRoomNo();
    }
};
class Hotel
{
private:
    Room *rooms[50];
    Guest *guests[50];
    Reservation *reservation[50];

    int roomCount;
    int guestCount;
    int reservationCount;

public:
    Hotel()
    {
        roomCount = 0;
        guestCount = 0;
        reservationCount = 0;
    }

    void addRoom(Room *room)
    {
        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i]->getRoomNo() == room->getRoomNo())
            {
                cout << "Duplicate room number!!!\n";
                return;
            }
        }

        rooms[roomCount++] = room;
        cout << "Room added successfully.\n";
    }

    void registerGuest(Guest *guest)
    {
        for (int i = 0; i < guestCount; i++)
        {
            if (guests[i]->getGuestID() == guest->getGuestID())
            {
                cout << "Duplicate guest ID!!!\n";
                return;
            }
        }

        guests[guestCount++] = guest;
        cout << "Guest registered successfully.\n";
    }

    Room *searchRoom(int roomNo)
    {
        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i]->getRoomNo() == roomNo)
            {
                return rooms[i];
            }
        }
        return nullptr;
    }

    Guest *searchGuest(int guestNo)
    {
        for (int i = 0; i < guestCount; i++)
        {
            if (guests[i]->getGuestID() == guestNo)
            {
                return guests[i];
            }
        }
        return nullptr;
    }

    void createReservation(int reservations, int guestID, int roomNo, int nights)
    {
        if (reservationCount >= 50)
        {
            cout << "Reservation limit reached!!!\n";
            return;
        }
        for (int i = 0; i < reservationCount; i++)
        {
            if (reservation[i]->getReservationID() == reservations)
            {
                cout << "Duplicate reservation ID!!!\n";
                return;
            }
        }

        Guest *guest = searchGuest(guestID);
        Room *room = searchRoom(roomNo);

        if (guest == nullptr || room == nullptr)
        {
            cout << "Guest or room not found!!!\n";
            return;
        }

        if (nights <= 0)
        {
            cout << "Invalid number of nights\n";
            return;
        }

        if (!room->getAvailiblity())
        {
            cout << "Room is already booked!!!\n";
            return;
        }

        Reservation *res = new Reservation(reservations, guest, room, nights);

        res->confirmReservation();

        if (res->isActive())
        {
            reservation[reservationCount++] = res;
        }
        else
        {
            delete res;
        }
    }

    void cancelReservation(int reservationID)
    {
        for (int i = 0; i < reservationCount; i++)
        {
            if (reservation[i]->getReservationID() == reservationID)
            {
                reservation[i]->cancelReservation();
                return;
            }
        }

        cout << "Reservation not found!!!\n";
    }

    void displayAvailableRooms() const
    {
        bool found = false;
        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i]->isAvailable())
            {
                rooms[i]->display();
                found = true;
            }
        }
        if (!found)
        {
            cout << "No Room available!!!\n";
        }
    }

    void displayReservation() const
    {
        if (reservationCount == 0)
        {
            cout << "No reservation found!!!\n";
            return;
        }
        for (int i = 0; i < reservationCount; i++)
        {
            reservation[i]->display();
        }
    }
};
int main()
{
    Hotel hotel;

    hotel.addRoom(new Room(1, "Single", 3000, true));
    hotel.addRoom(new Room(2, "double", 5000, true));
    hotel.addRoom(new Room(3, "Luxury", 8000, true));

    hotel.registerGuest(new Guest(1, "Muhammad Tahir", "03283123128"));
    hotel.registerGuest(new Guest(2, "Muhammad Tayyab", "03283123128"));

    hotel.registerGuest(new Guest(1, "Muhammad Ayyan", "03283123128"));

        cout << "\nBooking Room 1\n";
    hotel.createReservation(101, 1, 1, 3);

    cout << "\nTrying to book Room 1 again\n";
    hotel.createReservation(102, 2, 1, 2);

    cout << "\nReservations:\n";
    hotel.displayReservation();

    cout << "\nAvailable Rooms:\n";
    hotel.displayAvailableRooms();

    cout << "\nCancelling Reservation 101\n";
    hotel.cancelReservation(101);

    cout << "\nAvailable Rooms After Cancellation:\n";
    hotel.displayAvailableRooms();

    // Invalid cases
    Room invalidRoom(10, "Single", -500, true);
    Guest invalidGuest(5, "", "12345");

    hotel.createReservation(103, 2, 2, 0);

    return 0;
}