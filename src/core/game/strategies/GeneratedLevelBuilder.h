#ifndef GENERATED_LEVEL_BUILDER_H_
#define GENERATED_LEVEL_BUILDER_H_

class Field;
class Robot;
class RobotManager;

class GeneratedLevelBuilder {
public:
    GeneratedLevelBuilder(int field_width, int field_height);
    Robot* Build(int level_number, Field& field, RobotManager& manager,
                 int enemy_strength_percent) const;

private:
    int field_width_;
    int field_height_;
};

#endif