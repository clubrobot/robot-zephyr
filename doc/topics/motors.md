<!--! \defgroup motors Motors -->
<!--! \authors awing -->
<!--! \date 2026-12-07 -->

# Motors

Zephyr nous permet d'abstraire grandement la partie matérielle de la base roulante. Toutes les interactions avec le matériel sont faites en kernel space par les drivers. En conséquence on peut séparer le code en deux parties : la partie hardware (drivers) et la partie software (application).

## Drivers

Afin d'unifier les intéractions entre les divers types de moteurs, et les drivers (au sens hardware du terme) associés, chaque driver destiné à contrôler un moteur tel qu'il soit implémente les fonctions du sous-système moteur. Ces fonctions sont au nombre de deux :

`motors_set`

Permet de définir une caractéristique du moteur (ex: vitesse, position...). La liste des caractéristiques disponibles est définie par l'énumération `query`. Chaque driver implémente les caractéristiques qu'il supporte.

`motors_get`

Pour les moteurs qui le supportent (encodeur intégré, AX12) récupère une caractéristique du moteur tel que défini par l'énumération `query`. Chaque driver implémente les caractéristiques qu'il supporte.

## Application

Appeler les fonctions des drivers directement dans le code applicatif est possible mais n'est pas une bonne pratique. Ces fonctions sont lourdes et peu user friendly. Pour simplifier l'utilisation des moteurs (et des drivers en général), on créé des classes qui encapsulent ces drivers, ajoutent des fonctionnalités supplémentaire (limite de vitesse, PID...) et fournissent une interface simple à utiliser. On peut retrouver ces classes dans le namespace `motors`.

On se penche par exemple sur la classe `WheelMotor` destinée à contrôler les moteurs de la base roulante. Cette classe encapsule le device lui même et fournit une interface simple `WheelMotor::setSpeed(float speed)` pour définir la vitesse du moteur, au lieu de la fonction à 4 paramètres `motors_set(device, MOTOR_SPEED, channel, &value)` qu'est le driver.
