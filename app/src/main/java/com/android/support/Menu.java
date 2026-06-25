package com.android.support;

import android.annotation.SuppressLint;
import android.app.Activity;
import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.PixelFormat;
import android.opengl.GLSurfaceView;
import android.os.Build;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;

import static android.view.ViewGroup.LayoutParams.MATCH_PARENT;

public class Menu {
    static {
        System.loadLibrary("MyLibName");
    }

    public static final String TAG = "Mod_Menu";

    FrameLayout rootFrame;
    WindowManager mWindowManager;
    WindowManager.LayoutParams vmParams;
    Context getContext;
    MenuGLSurfaceView glSurfaceView;
    boolean viewAttached;

    // Native functions kept for JNI registration mapping
    native void Init(Context context, TextView title, TextView subTitle);
    native String Icon();
    native String IconWebViewData();
    native String[] GetFeatureList();
    native String[] SettingsList();
    native boolean IsGameLibLoaded();
    public static native void nativeTouchEvent(int action, float x, float y);
    public static native void nativeSurfaceCreated();
    public static native void nativeSurfaceChanged(int width, int height);
    public static native void nativeSurfaceDraw();
    public static native void nativeSurfaceDestroyed();
    public static native void nativeSetIconPath(String path);

    private void extractAsset(Context ctx, String assetName) {
        try {
            File outFile = new File(ctx.getFilesDir(), assetName);
            if (outFile.exists()) return; // Already extracted
            InputStream is = ctx.getAssets().open(assetName);
            OutputStream os = new FileOutputStream(outFile);
            byte[] buf = new byte[4096];
            int len;
            while ((len = is.read(buf)) > 0) {
                os.write(buf, 0, len);
            }
            os.close();
            is.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public Menu(Context context) {
        getContext = context;
        Preferences.context = context;

        // Extract icon.png from assets to internal storage
        extractAsset(context, "icon.png");
        File iconFile = new File(context.getFilesDir(), "icon.png");
        nativeSetIconPath(iconFile.getAbsolutePath());

        rootFrame = new FrameLayout(context);
        glSurfaceView = new MenuGLSurfaceView(context);
        rootFrame.addView(glSurfaceView, new FrameLayout.LayoutParams(MATCH_PARENT, MATCH_PARENT));

        // Touch on glSurfaceView with getX/getY for correct coordinates
        glSurfaceView.setOnTouchListener(new View.OnTouchListener() {
            @Override
            public boolean onTouch(View view, MotionEvent motionEvent) {
                nativeTouchEvent(motionEvent.getActionMasked(), motionEvent.getX(), motionEvent.getY());
                return true;
            }
        });
    }

    public void ShowMenu() {
        if (glSurfaceView != null) {
            glSurfaceView.onResume();
        }
    }

    @SuppressLint("WrongConstant")
    public void SetWindowManagerWindowService() {
        int iparams = Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.O ? 2038 : 2002;
        vmParams = new WindowManager.LayoutParams(
                MATCH_PARENT,
                MATCH_PARENT,
                iparams,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE |
                WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL |
                WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN |
                WindowManager.LayoutParams.FLAG_SPLIT_TOUCH,
                PixelFormat.TRANSPARENT);
        vmParams.gravity = Gravity.TOP | Gravity.LEFT;
        vmParams.x = 0;
        vmParams.y = 0;

        mWindowManager = (WindowManager) getContext.getSystemService(Context.WINDOW_SERVICE);
        mWindowManager.addView(rootFrame, vmParams);
        viewAttached = true;
    }

    @SuppressLint("WrongConstant")
    public void SetWindowManagerActivity() {
        vmParams = new WindowManager.LayoutParams(
                MATCH_PARENT,
                MATCH_PARENT,
                WindowManager.LayoutParams.TYPE_APPLICATION,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE |
                WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL |
                WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN |
                WindowManager.LayoutParams.FLAG_SPLIT_TOUCH,
                PixelFormat.TRANSPARENT
        );
        vmParams.gravity = Gravity.TOP | Gravity.LEFT;
        vmParams.x = 0;
        vmParams.y = 0;

        mWindowManager = ((Activity) getContext).getWindowManager();
        mWindowManager.addView(rootFrame, vmParams);
        viewAttached = true;
    }

    public void setVisibility(int visibility) {
        if (rootFrame != null) {
            rootFrame.setVisibility(visibility);
        }
    }

    public void onDestroy() {
        if (glSurfaceView != null) {
            glSurfaceView.onPause();
            glSurfaceView.queueEvent(new Runnable() {
                @Override
                public void run() {
                    nativeSurfaceDestroyed();
                }
            });
        }
        if (mWindowManager != null && rootFrame != null && viewAttached) {
            mWindowManager.removeView(rootFrame);
            viewAttached = false;
        }
    }

    private static final class MenuGLSurfaceView extends GLSurfaceView {
        MenuGLSurfaceView(Context context) {
            super(context);
            setEGLContextClientVersion(3);
            setEGLConfigChooser(8, 8, 8, 8, 16, 0);
            getHolder().setFormat(PixelFormat.TRANSLUCENT);
            setZOrderOnTop(true);
            setPreserveEGLContextOnPause(true);
            setRenderer(new Renderer() {
                @Override
                public void onSurfaceCreated(javax.microedition.khronos.opengles.GL10 gl,
                                             javax.microedition.khronos.egl.EGLConfig config) {
                    nativeSurfaceCreated();
                }

                @Override
                public void onSurfaceChanged(javax.microedition.khronos.opengles.GL10 gl,
                                             int width,
                                             int height) {
                    nativeSurfaceChanged(width, height);
                }

                @Override
                public void onDrawFrame(javax.microedition.khronos.opengles.GL10 gl) {
                    nativeSurfaceDraw();
                }
            });
            setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
        }

        @Override
        public void surfaceDestroyed(android.view.SurfaceHolder holder) {
            queueEvent(new Runnable() {
                @Override
                public void run() {
                    nativeSurfaceDestroyed();
                }
            });
            super.surfaceDestroyed(holder);
        }
    }
}
