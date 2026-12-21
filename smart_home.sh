
#!/bin/bash

# ==================================
# SMART HOME - COMMAND INTERFACE
# ==================================

BROKER="localhost"
PORT="1883"

# -------- RGB CONTROL --------

allumer() {
    local couleur="$1"
    local commande=""

    case "${couleur,,}" in
        rouge|red)       commande="RED" ;;
        vert|green)      commande="GREEN" ;;
        bleu|blue)       commande="BLUE" ;;
        jaune|yellow)    commande="YELLOW" ;;
        violet|purple)   commande="PURPLE" ;;
        blanc|white)     commande="WHITE" ;;
        eteindre|off)    commande="OFF" ;;

        *)
            echo "Couleur inconnue : $couleur"
            echo "Choix : rouge, vert, bleu, jaune, violet, blanc, eteindre"
            return 1
            ;;
    esac

    mosquitto_pub -h "$BROKER" -p "$PORT" \
        -t "home/rgb/set" -m "$commande"

    if [ $? -eq 0 ]; then
        echo "Commande envoyee : $commande"
    else
        echo "Erreur : impossible d'envoyer la commande MQTT."
    fi
}
# -------- GARAGE SERVO CONTROL --------


# -------- GARAGE CONTROL --------

garage() {

    local action="${1,,}"
    local commande=""

    case "$action" in

        ouvrir|open)
            commande="OPEN"
            ;;

        fermer|close)
            commande="CLOSE"
            ;;

        statut|status)

            echo "Mesure de la distance..."

            local reponse

            reponse=$(
                mosquitto_sub -h "$BROKER" -p "$PORT" \
                    -t "home/garage/distance/status" -C 1 -W 4 &
                SUB_PID=$!
                sleep 0.5

                mosquitto_pub -h "$BROKER" -p "$PORT" \
                    -t "home/garage/distance/request" -m "REQUEST"

                wait "$SUB_PID"
            2>/dev/null )

            if [[ -z "$reponse" ]]; then
                echo "Aucune réponse du capteur."

            elif [[ "$reponse" == "NO_ECHO" ]]; then
                echo "Aucun objet détecté ou objet trop loin."

            else
                echo "Distance mesurée : $reponse cm"

                awk -v d="$reponse" 'BEGIN {
                    if (d < 20)
                        print "Statut : TRES PROCHE"
                    else if (d <= 150)
                        print "Statut : Objet detecte"
                    else
                        print "Statut : Aucun objet proche / trop loin"
                }'
            fi

            return 0
            ;;

        *)
            echo "Utilisation :"
            echo "  garage ouvrir"
            echo "  garage fermer"
            echo "  garage statut"
            return 1
            ;;
    esac

    mosquitto_pub -h "$BROKER" -p "$PORT" \
        -t "home/garage/door/set" -m "$commande"

    if [ $? -eq 0 ]; then
        echo "Commande garage envoyee : $commande"
    else
        echo "Erreur MQTT"
    fi
}

# -------- SECURITY ALERT LISTENER --------

security_listener() {

    echo "Security system active. Waiting for alerts..."

    while IFS= read -r message; do

        if [[ "$message" == "SECURITY_ALERT_3_ATTEMPTS" ]]; then

            echo ""
            echo "!!! SECURITY ALERT !!!"
            echo "Three incorrect PIN attempts detected."

            read -r -p "Do you want to activate the buzzer? (yes/no): " answer </dev/tty

            case "${answer,,}" in

                o|oui|y|yes)
                    mosquitto_pub -h "$BROKER" -p "$PORT" \
                        -t "home/alarm/set" -m "ON"
                    echo "Buzzer activated!"
                    ;;

                n|non|no)
                    echo "Buzzer not activated."
                    ;;

                *)
                    echo "Invalid answer. No action taken."
                    ;;
            esac

            echo ""
        fi

    done < <(mosquitto_sub -h "$BROKER" -p "$PORT" \
        -t "home/security/event")
}
# -------- STOP ALARM --------

alarme_stop() {
    mosquitto_pub -h "$BROKER" -p "$PORT" \
        -t "home/alarm/set" -m "OFF"
    echo "Buzzer stopped."
}


