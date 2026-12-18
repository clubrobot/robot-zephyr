target_sources(app PRIVATE main.cpp motors/WheelMotor.cpp sensors/Codewheel.cpp)

target_sources_ifdef(CONFIG_ACTIONS app PRIVATE threads/actions.cpp)
target_sources_ifdef(CONFIG_BRAIN   app PRIVATE threads/brain.cpp)
target_sources_ifdef(CONFIG_IHM     app PRIVATE threads/ihm.cpp)
target_sources_ifdef(CONFIG_MOTOR   app PRIVATE threads/motor.cpp)
