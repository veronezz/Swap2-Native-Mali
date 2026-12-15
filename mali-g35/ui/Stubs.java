package dev.nxnative.android;
import android.content.Context;
import android.widget.*;
import android.view.View;
import android.app.Activity;
class MainActivity extends Activity {}
class Game {String titleId;}
class LauncherTheme {static native void apply(Activity a);}
class Ui {
 enum Kind{TONAL,PRIMARY}
 static native View add(LinearLayout l,View v,int gap);
 static native Button button(Context c,CharSequence s,Kind k,View.OnClickListener cb);
 static native TextView body(Context c,CharSequence s);
 static native TextView section(Context c,CharSequence s);
 static native LinearLayout card(Context c);
 static native int dp(Context c,float n);
}
