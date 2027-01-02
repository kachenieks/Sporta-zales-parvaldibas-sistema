# Arhitektūras diagramma

Diagramma ir uzrakstīta Mermaid formātā, to automātiski attēlo GitHub, GitLab un VS Code (ar Mermaid paplašinājumu).

## Klašu diagramma

```mermaid
classDiagram
    class Person {
        <<abstract>>
        -int id_
        -string firstName_
        -string lastName_
        -string phone_
        +getId() int
        +getFullName() string
        +setPhone(phone)
        +getRole()* string
        +describe() string
        +toRecord()* string
        #baseFields() vector~string~
    }
    class Client {
        -string email_
        -string registrationDate_
        +fromRecord(fields)$ Client
    }
    class Trainer {
        -string specialization_
        +fromRecord(fields)$ Trainer
    }
    class MembershipPlan {
        -int id_
        -string name_
        -int durationDays_
        -double price_
    }
    class Membership {
        -int id_
        -int clientId_
        -int planId_
        -string startDate_
        -string endDate_
        -double pricePaid_
        +isActiveOn(date) bool
    }
    class TrainingSession {
        -int id_
        -string title_
        -string date_
        -string time_
        -int trainerId_
        -int capacity_
        -vector~int~ participants_
        +addParticipant(clientId)
        +removeParticipant(clientId)
    }
    class AttendanceRecord {
        -int id_
        -int clientId_
        -string checkIn_
        -string checkOut_
        +isInside() bool
    }
    class GymSystem {
        +createClient(...) int
        +assignMembership(...) int
        +extendMembership(...) int
        +registerClient(sessionId, clientId)
        +checkIn(clientId, dateTime) int
        +getTotalRevenue() double
        +searchTrainers(query) vector
        +getAttendanceByDate(date) vector
    }
    class Storage {
        +load(gym) LoadReport
        +save(gym)
    }
    class Menu {
        +run()
    }
    class Utils {
        <<namespace>>
        +readInt()
        +isValidDate()
        +addDays()
    }

    Person <|-- Client
    Person <|-- Trainer
    GymSystem o-- Client
    GymSystem o-- Trainer
    GymSystem o-- MembershipPlan
    GymSystem o-- Membership
    GymSystem o-- TrainingSession
    GymSystem o-- AttendanceRecord
    Membership ..> Client : clientId
    Membership ..> MembershipPlan : planId
    TrainingSession ..> Trainer : trainerId
    AttendanceRecord ..> Client : clientId
    Menu --> GymSystem : izsauc
    Menu --> Storage : saglabā datus
    Storage --> GymSystem : ielasa / saglabā
    Menu ..> Utils
    Storage ..> Utils
    GymSystem ..> Utils
```

## Slāņi

```mermaid
flowchart TD
    A[main.cpp] --> B[Menu: konsoles izvēlnes]
    B --> C[GymSystem: datu un noteikumu loģika]
    B --> D[Storage: teksta faili]
    C --> E[Modeļa klases: Person, Client, Trainer, MembershipPlan, Membership, TrainingSession, AttendanceRecord]
    D --> E
    D --> F[(data/*.txt)]
    B --> G[Utils: ievade, datumi, validācija]
    C --> G
    D --> G
    E --> G
```
