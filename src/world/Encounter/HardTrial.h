#pragma once

#include "Encounter.h"
#include <map>

namespace Sapphire::World::Encounter
{
  // Per-pull state. Each trial owns its timers and persistent objects.
  class HardTrial
  {
  public:
    using Point = Common::Vector3;
    using Player = Entity::PlayerPtr;
    using Enemy = Entity::BNpcPtr;
    struct Guidance
    {
      Point center;
      float radius;
      bool inside;
      uint32_t actor; // zero applies to the whole party
    };

    // Two seconds of movement plus a steering tick. With the rows 1.5 s
    // apart, later rows remain available until the first has exploded.
    static constexpr uint64_t burstAvoidanceMs = 2200;
    static bool supports( uint32_t territory, const std::string& key );
    HardTrial( Encounter& encounter, uint32_t territory, uint64_t time );
    void update( uint64_t time );
    void clear();
    bool allows( uint32_t action );
    void onCast( const Enemy& source, uint32_t action, const Entity::CharaPtr& target, uint64_t time );
    const std::vector< Guidance >& guidance() const { return hints; }
    unsigned count( uint32_t action ) const;
    bool finished( uint32_t action ) const { return completed.count( action ) != 0; }
    bool garudaHealer( uint32_t layout ) const;
    bool garudaPriority( uint32_t layout ) const;
    static void stageMoogle( const Enemy& npc, const Point& center );
    uint64_t guardActionStart() const;
    bool guardWaveDue( size_t wave ) const;
    bool awaitingGuards() const;
    bool converterReady() const;
    bool deckWaveReady() const;
    bool summonKing();
    uint16_t mementoPotency( uint16_t base ) const;
    Enemy boulderFor( const Entity::Chara& actor ) const;
    bool frozen( const Entity::Chara& actor ) const;
    uint16_t aerialBlastPotency( uint16_t base ) const;

  private:
    Encounter& fight;
    const uint32_t zone;
    const uint64_t start;
    uint64_t now{};
    Enemy boss;
    std::vector< Player > party; // living players and virtual party, sorted by ID
    std::vector< Guidance > hints; // rebuilt each update
    std::map< uint32_t, uint64_t > timers;
    std::map< uint32_t, unsigned > counts;
    struct Applied { std::weak_ptr< Entity::Chara > target; uint16_t status; uint32_t source; };
    std::vector< Applied > applied;

    // due advances the timer on success. Use a distinct key for each independent event.
    bool due( uint32_t key, uint32_t firstMs, uint32_t periodMs );
    bool castDue( const Enemy& source, uint32_t action, uint32_t firstMs, uint32_t periodMs );
    bool resolved( uint32_t action, uint32_t firstMs, uint32_t periodMs );
    std::map< uint32_t, Action::ActionPtr > pending;
    std::set< uint32_t > completed;
    Action::ActionPtr transition;
    void updateTransition();
    void record( uint32_t action );
    void playTimeline( uint32_t id ) const;
    void battleTalk( uint32_t row ) const;
    void announce( uint32_t row ) const;
    void notice( const std::string& text ) const;
    void hit( const Player& player, uint32_t amount ) const;
    void status( const Entity::CharaPtr& target, uint16_t id, uint32_t durationMs, bool lock = false );
    void remove( const Entity::CharaPtr& target, uint16_t id );
    // Ground casts use independent native subactors with their own telegraphs.
    bool circle( uint32_t action, Point pos, uint16_t potency );
    bool signal( const Enemy& source, uint32_t action, const Entity::CharaPtr& target );
    void avoid( Point pos, float radius, uint32_t actor = 0 );
    void seek( Point pos, float radius, uint32_t actor = 0 );
    static float distance( Point a, Point b );

    struct Lightning;
    struct Wind;
    struct Ice;
    struct Guard;
    struct Deck;
    struct Motion
    {
      uint32_t action{}, flags{};
      uint64_t since{};
      bool arrived{}, ready{}, landing{};
      uint32_t returnMs{};
      Point from{}, to{};
      Action::ActionPtr cast;
    } motion;
    void beginMotion( uint32_t action );
    void updateMotion();
    void endMotion();
    void vanish( const Enemy& actor );
    static void travel( const Enemy& actor, Point pos, float heading, uint64_t time );
    struct Fire
    {
      struct Double
      {
        Enemy actor;
        Action::ActionPtr cast;
        Point from{}, to{};
        uint64_t dashAt{};
      };
      std::vector< Double > doubles;
      Action::ActionPtr cyclone;
      float heading{}, gap{};
      uint64_t dashAt{}, eruptionAt{}, safeUntil{};
      unsigned lanes{}, plume{}, waves{};
      bool nailsShown{}, warned{}, landed{};
      uint64_t afterHellfire{};
      Action::ActionPtr eruption;
      std::vector< Player > targets;
    } fire;
    struct Earth;
    std::shared_ptr< Lightning > lightning;
    std::shared_ptr< Wind > wind;
    std::shared_ptr< Ice > ice;
    std::shared_ptr< Guard > guard;
    std::shared_ptr< Deck > deck;
    std::shared_ptr< Earth > earth;
    void ramuh();
    void clearRamuh();
    void garuda();
    void clearGaruda();
    void clearGuards();
    void clearIce();
    void shiva();
    bool shivaAllows( uint32_t action ) const;
    void moogles();
    bool guardAllows( uint32_t action ) const;
    void guardMarker( const Player& target, bool show ) const;
    bool deckMoving() const;
    void clearDeck();
    void leviathan();
    unsigned followUps{};
    uint32_t followAction{};
    uint64_t followAt{};
    void ravana();
    void titan();
    void titanRotation();
    void titanBombs();
    void ifrit();
  };
}
