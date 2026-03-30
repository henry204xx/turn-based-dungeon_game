#ifndef STATS_HPP
#define STATS_HPP

class Stats {
    private:
        int strength;
        int intelligence;
        int agility;
        int defense;
        int speed;

    public:
        Stats();
        Stats(int str, int intl, int agi, int def, int spd);
        Stats(const Stats& other);
        ~Stats();
        bool operator==(Stats const& o) const;
        Stats operator+(Stats const& o) const;

        // Getter
        int getStrength() const;
        int getIntelligence() const;
        int getAgility() const;
        int getDefense() const;
        int getSpeed() const;

        // Setter
        void setStrength(int str);
        void setIntelligence(int intl);
        void setAgility(int agi);
        void setDefense(int def);
        void setSpeed(int spd);
};

#endif
