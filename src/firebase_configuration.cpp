#include <FirebaseESP32.h>
#include "configuration.h"

FirebaseData fbd;      //Firebase data object to handle data operations
FirebaseAuth auth;     //Firebase authorization object to handle authentication 
FirebaseConfig config1; //Firebase configuration object to handle configuration

void ConfigureFirebase()
 {
    config1.database_url = M_FIREBASE_HOST;
    config1.signer.tokens.legacy_token = M_FIREBASE_AUTH;

    Firebase.begin(&config1, &auth);
    Firebase.reconnectWiFi(true);
}

void SendDataToFirebase(int result)
 {
      if (result > 0.7) 
    {
        Firebase.setInt(fbd, "/person_detected", 1);
    } 
    else
     {
        Firebase.setInt(fbd, "/person_detected", 0);
    }
}