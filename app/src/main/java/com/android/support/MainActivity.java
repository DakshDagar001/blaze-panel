package com.android.support;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class MainActivity extends Activity {

    //Only if you have changed MainActivity to yours and you wanna call game's activity.
    public String GameActivity = "com.unity3d.player.UnityPlayerActivity";
    public boolean hasLaunched = false;

    //To call onCreate, please refer to README.md
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        //To launch game activity
        if (!hasLaunched) {
            hasLaunched = true;
            try {
                // Try to launch the game's main activity
                Class<?> gameClass = Class.forName(GameActivity);
                MainActivity.this.startActivity(new Intent(MainActivity.this, gameClass));
            } catch (ClassNotFoundException e) {
                Log.e("Mod_menu", "Error. Game's main activity does not exist. Running standalone.");
                // Game activity not found — that's fine, we continue to start the menu overlay
            }
        }

        // Always start the mod menu overlay service
        Main.Start(this);
    }
}
