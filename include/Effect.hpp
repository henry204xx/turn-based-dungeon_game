    #ifndef EFFECT_HPP
    #define EFFECT_HPP

    #include <iostream>
    #include <vector>
    #include <map>
    using namespace std;

    class Unit;
    class Skill;

    // Effects that is applied once
    class Effect{
        protected:
            string name;
            string description;
            int delay;
            int duration;
            map<string, double> effectorMod; // map of mods (hp, mana, attack, stats (also can represent %)) and their modifier value
            map<string, double> targetMod; // map of mods (hp, mana, attack, stats (also can represent %)) and their modifier value

        public:
            Effect();
            Effect(
                string name, 
                string description, 
                int delay, 
                int duration, 
                map<string, double> effectorMod, 
                map<string, double> targetMod);
            Effect(const Effect& other);
            virtual ~Effect();

            // Getter
            string getName();
            string getDescription();
            int getDelay();
            int getDuration();
            map<string, double>& getEffectorMods(); // acts as a setter as well
            map<string, double>& getTargetMods(); // acts as a setter as well

            // Setter
            void setName(string name);
            void setDescription(string description);
            void setDelay(int delay);
            void setDuration(int duration);

            // Other methods
            void virtual attach(Unit& user, Unit& target);
            void virtual apply(Unit& user, Unit& target);
            void virtual applyHealth(Unit& user, Unit& target);
            void virtual remove(Unit& user, Unit& target);
    };

    // Effects that is applied per turn
    class TurnBasedEffect : public Effect{
        public:
            // Class based methods
            TurnBasedEffect();
            TurnBasedEffect(string name, 
                string description, 
                int delay, 
                int duration, 
                map<string, double> effectorMod, 
                map<string, double> targetMod);
            TurnBasedEffect(const TurnBasedEffect &other);
            ~TurnBasedEffect();

            // Other methods
            void apply(Unit& user, Unit& target, int remainingDuration);
            void remove(Unit& user, Unit& target, int remainingDuration);
            void attach(Unit& user, Unit& target);
    };

    // Effects controller during battle
    class UnitEffect{
        private:
            Effect* effect;
            Unit* user;
            Unit* target;
            int remainingDelay;
            int remainingDuration;
        public:
            UnitEffect(Effect* e, Unit* u, Unit* t, int remainigDelay, int remainingDuration);

            // Getter
            Effect* getEffect() const;
            Unit* getUser() const;
            Unit* getTarget() const;
            int getRemainingDelay() const;
            int getRemainingDuration() const;

            // Setter
            void setEffect(Effect* eff);
            void setUser(Unit* u);
            void setTarget(Unit* t);
            void setRemainingDelay(int rd);
            void setRemainingDuration(int );

            void beforeTurnApply();
            void afterTurnApply();
            
    };

    // // ========================== Tambahan ==========================
    class Cleanse : public Effect{
    public:
        Cleanse();
        void apply(Unit& u, Unit& target);
    };

    class Disable : public Effect{
    protected:
        vector<Skill*> skills;
    public:
        Disable(int duration);
        void apply(Unit& user, Unit& target);
        void remove(Unit& user, Unit& target);
    };

    class SoulSiphonLifeSteal : public Effect{
    private:
        int damage;
    public:
        SoulSiphonLifeSteal(int damage);
        void apply(Unit& user, Unit& target);
    };

    class Rage : public Effect{
    public:
        Rage();

        void apply(Unit& user, Unit& target);
    };

    // TO BE ADDED

    #endif