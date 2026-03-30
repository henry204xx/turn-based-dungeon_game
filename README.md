<!-- # SOLO LEVELING KOK TURN BASED?!?
Run the line below to run the program -->

#  Purry Leveling - IF2010 Pemrograman Berorientasi Objek 

## Project Description
**Purry Leveling** is a **Command Line Interface (CLI)** game developed in **C++**. Players take on the role of an O.W.C.A agent exploring dungeons to defeat monsters, collect items, and save the world. Players explore O.W.C.A with a **character** that has unique abilities.

## Key Features
- **System** with various difficulty levels
- **Character Classes**: Assassin, Berserker, Fighter, Mage, Necromancer
- **Skill Graph** and **Mastery System**
- **Dynamic Effect System**
- **Mob** and **Boss Battles** with unique skills
- **Shop** and **Inventory Management**
- **Save/Load** game state
- **Quest System** on every level (bonus)
- **Gacha** (bonus)

## How to Run
### Linux
1. Use **Linux** or **WSL with C++17**.
2. Clone repository:
   ```bash
   git clone https://github.com/Labpro-21/if2010-2425-tubes-1-xxi
   ```
3. Clean up compiled files (optional):
   ```bash
   make clean
   ```
4. Compile using makefile:
   ```bash
   make build
   ```
5. Run the program:
   ```bash
   make run
   ```

## Configuration
- Configuration files are located in the `data/` folder.

## Folder Structure
```
.
├── data/        # Game configuration
├── include/     # Header files
├── src/         # Source code program
├── Makefile
└── README.md
```
## Class Structure (OOP Concepts)
- **Inheritance & Polymorphism**: 
  - Unit
    - Character (Assassin, Berseker, Fighter, Mage, and Necromancer)
    - Mob
    - Ally
  - IItem
    - Consumable Item (Potion, EnhanceExp)
    - Equipment Item (Weapon, Armor, Pendant)
- **Abstract Classes & Virtual Functions**:
  - Unit
  - IItem
- **Exception Handling**:
  - Unit
  - Character
   - Dungeon
   - GameState
- **Operator Overloading**: 
  - Unit 
  - Stats
- **Generic Programming**: 
  - GameState
- **STL**: `std::vector`, `std::map`, `std::pair`, `std::array`, `std::queue`,`std::algorithm`.

## Bonus Creativity
- Quest
- Gacha

## Contributors
- Muhammad Ghifary Komara Putra 13523066
- Muh Rusmin Nurwadin 13523068
- Aryo Wisanggeni 13523100
- Henry Filberto Shenelo 13523108
- Andrew Isra Saputra DB 13523110

## License
Tugas Besar IF2010 - Pemrograman Berorientasi Objek, Institut Teknologi Bandung 2025.
