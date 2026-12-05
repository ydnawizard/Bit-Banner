package com.example.esp32_clock_app

import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Button
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.platform.LocalConfiguration
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.sp
import androidx.compose.ui.unit.dp


@Composable
//Home Screen Menu
fun HomeScreen(onNavigate: (Screen) -> Unit = {}) {
    val configuration = LocalConfiguration.current
    val screenWidth = configuration.screenWidthDp.dp
    val screenHeight = configuration.screenHeightDp.dp
    val horizontalPadding = (screenWidth * 0.03f).coerceIn(12.dp, 32.dp)
    val verticalPadding = (screenHeight * 0.055f).coerceIn(12.dp, 32.dp)
    Column(
        modifier = Modifier
            .fillMaxSize()
            .padding(horizontal = horizontalPadding, vertical = verticalPadding),
        verticalArrangement = Arrangement.spacedBy(12.dp),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        Text("Bit Banner", fontSize = 30.sp)
        FleetButton()
        DisplayButton(onNavigate)
    }
}

@Composable
//Fleet Button
fun FleetButton(onClick: () -> Unit = {}) {
    Button(onClick = { onClick() }) {
        Text("Fleet")
    }
}

@Composable
//Display Button
fun DisplayButton(onNavigate: (Screen) -> Unit) {
    Button(onClick = { onNavigate(Screen.Display) } ) {
        Text("Display")
    }
}

@Preview
@Composable
fun PreviewHomeScreen() {
    HomeScreen()
}
