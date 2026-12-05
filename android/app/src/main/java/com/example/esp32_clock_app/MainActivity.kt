package com.example.esp32_clock_app

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.getValue
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.compose.ui.tooling.preview.Preview
import com.example.esp32_clock_app.ui.theme.Esp32_clock_appTheme

enum class Screen {Home,Display}

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent {
            AppRoot()
                }
    }
}


@Composable
//Entry Point
fun AppRoot() {
    var currentScreen by remember { mutableStateOf(Screen.Home) }
    when (currentScreen) {
        Screen.Home -> HomeScreen(
            onNavigate = { destination -> currentScreen = destination }
        )
        Screen.Display -> DisplayScreen(
            onNavigate = { destination -> currentScreen = destination }
        )
    }
}




