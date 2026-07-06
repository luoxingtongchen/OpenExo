package com.example.andriod_app.ui.screens

import android.content.Intent
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.statusBarsPadding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.core.content.FileProvider
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import com.example.andriod_app.ui.language.AppLanguage
import com.example.andriod_app.ui.language.saveStatus
import com.example.andriod_app.ui.language.text
import com.example.andriod_app.ui.theme.*
import com.example.andriod_app.viewmodel.AuthViewModel
import com.example.andriod_app.viewmodel.BleViewModel
import com.example.andriod_app.viewmodel.TrialViewModel

@Composable
fun EndTrialScreen(
    bleVm: BleViewModel,
    trial: TrialViewModel,
    auth: AuthViewModel,
    language: AppLanguage,
    onReturn: () -> Unit
)
{
    val ctx = LocalContext.current
    val csvName by trial.csv.currentFileName.collectAsStateWithLifecycle()
    val rowCount by trial.csv.rowCount.collectAsStateWithLifecycle()
    val saveStatus by trial.saveStatus.collectAsStateWithLifecycle()
    val markCount by bleVm.ble.markCount.collectAsStateWithLifecycle()
    val user by auth.user.collectAsStateWithLifecycle()

    var fileName by remember(csvName) { mutableStateOf(csvName.removeSuffix(".csv")) }
    var notes by remember { mutableStateOf("") }
    var showDiscard by remember { mutableStateOf(false) }

    val durStr = remember(rowCount) { trial.csv.durationFormatted() }
    val sizeStr = remember(rowCount) { trial.csv.lastFileSize() }

    //confirm dialog before discarding
    if(showDiscard){
        AlertDialog(
            onDismissRequest = { showDiscard = false },
            title = { Text(language.text("丢弃数据？", "Discard Data?")) },
            text = {
                Text(language.text(
                    "这将永久删除本次实验的 CSV 文件。",
                    "This will permanently delete the CSV file for this trial."
                ))
            },
            confirmButton = {
                TextButton(onClick = {
                    showDiscard = false
                    trial.discardTrial()
                    onReturn()
                }) { Text(language.text("丢弃", "Discard"), color = ExoRed) }
            },
            dismissButton = {
                TextButton(onClick = { showDiscard = false }){ Text(language.text("保留", "Keep")) }
            }
        )
    }

    Column(
        modifier = Modifier.fillMaxSize().background(DarkBg).navigationBarsPadding()
    ) {

        //header - colored bg extends behind status bar, content gets statusBarsPadding
        Column(
            horizontalAlignment = Alignment.CenterHorizontally,
            modifier = Modifier.fillMaxWidth().background(CardBg).statusBarsPadding()
                .padding(vertical = 24.dp)
        ){
            Icon(Icons.Default.CheckCircle, contentDescription = null,
                tint = ExoGreen, modifier = Modifier.size(48.dp))
            Spacer(Modifier.height(8.dp))
            Text(language.text("实验完成", "Trial Complete"), fontSize = 22.sp, fontWeight = FontWeight.Bold, color = Color.White)
            Text(language.text("检查并保存数据", "Review and save your data"), color = GrayText, fontSize = 14.sp)
        }

        Column(
            modifier = Modifier.weight(1f).verticalScroll(rememberScrollState()).padding(16.dp)
        ) {
            //file detials card
            Column(modifier = Modifier.fillMaxWidth().clip(RoundedCornerShape(12.dp))
                .background(CardBg).padding(14.dp)) {
                Text(language.text("文件详情", "FILE DETAILS"), color = GrayText, fontSize = 12.sp, fontWeight = FontWeight.SemiBold)
                Spacer(Modifier.height(10.dp))
                FileInfoRow(language.text("文件", "File"), csvName.ifEmpty{ language.text("（无）", "(none)") })
                FileInfoRow(language.text("大小", "Size"), sizeStr)
                FileInfoRow(language.text("数据点", "Data Points"), rowCount.toString())
                FileInfoRow(language.text("标记", "Marks"), markCount.toString())
                FileInfoRow(language.text("时长", "Duration"), durStr)
            }

            Spacer(Modifier.height(16.dp))

            //rename feild
            Column(modifier = Modifier.fillMaxWidth()
                .clip(RoundedCornerShape(12.dp)).background(CardBg).padding(14.dp)){
                Text(language.text("重命名文件", "RENAME FILE"), color = GrayText, fontSize = 12.sp, fontWeight = FontWeight.SemiBold)
                Spacer(Modifier.height(8.dp))
                Row(verticalAlignment = Alignment.CenterVertically) {
                    OutlinedTextField(
                        value = fileName, onValueChange = { fileName = it },
                        textStyle = LocalTextStyle.current.copy(
                            color = Color.White, fontFamily = FontFamily.Monospace, fontSize = 13.sp),
                        modifier = Modifier.weight(1f), singleLine = true)
                    Spacer(Modifier.width(6.dp))
                    Text(".csv", color = GrayText, fontFamily = FontFamily.Monospace)
                }
            }

            Spacer(Modifier.height(16.dp))

            //notes box
            Column(modifier = Modifier.fillMaxWidth().clip(RoundedCornerShape(10.dp))
                .background(CardBg).padding(14.dp)) {
                Text(language.text("实验备注", "TRIAL NOTES"), color = GrayText, fontSize = 12.sp)
                Spacer(Modifier.height(8.dp))
                OutlinedTextField(
                    value = notes,
                    onValueChange = { notes = it },
                    placeholder = { Text(language.text("添加备注...", "Add notes..."), color = GrayText) },
                    textStyle = LocalTextStyle.current.copy(color = Color.White),
                    modifier = Modifier.fillMaxWidth().heightIn(min = 80.dp),
                    minLines = 3)
            }

            Spacer(Modifier.height(12.dp))

            //--- AI ASSISTED ---
            //share / export csv via FileProvider intent (csv export = AI-assisted task
            //per part 1 docs). AI wrote the FileProvider uri grant + ACTION_SEND chooser.
            Button(onClick = {
                    val f = trial.csv.lastFile() ?: return@Button
                    try {
                        val uri = FileProvider.getUriForFile(
                            ctx, "${ctx.packageName}.fileprovider", f)
                        val intent = Intent(Intent.ACTION_SEND).apply{
                            type = "text/csv"
                            putExtra(Intent.EXTRA_STREAM, uri)
                            addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)
                        }
                        ctx.startActivity(Intent.createChooser(intent, language.text("分享实验 CSV", "Share trial CSV")))
                    } catch(e: Exception) {
                        //fileprovider not configured - fall back to sending text
                        val intent = Intent(Intent.ACTION_SEND).apply{
                            type = "text/plain"
                            putExtra(Intent.EXTRA_TEXT, language.text("实验 CSV：${f.absolutePath}", "Trial CSV: ${f.absolutePath}"))
                        }
                        ctx.startActivity(Intent.createChooser(intent, language.text("分享实验信息", "Share trial info")))
                    }
                },
                shape = RoundedCornerShape(12.dp),
                colors = ButtonDefaults.buttonColors(containerColor = CardBg),
                modifier = Modifier.fillMaxWidth()){
                Icon(Icons.Default.Share, contentDescription = null, modifier = Modifier.size(16.dp), tint = ExoBlue)
                Spacer(Modifier.width(8.dp))
                Text(language.text("分享 / 导出 CSV", "Share / Export CSV"), color = Color.White)
            }

            //cloud save status txt
            if(saveStatus != null) {
                Spacer(Modifier.height(8.dp))
                Text(language.saveStatus(saveStatus!!), color = GrayText, fontSize = 12.sp,
                    modifier = Modifier.padding(horizontal = 4.dp))
            }
        }

        //bottom save / discard buttons
        HorizontalDivider(color = GrayText.copy(alpha = 0.3f))
        Column(modifier = Modifier.padding(16.dp)) {
            Button(onClick = {
                    //rename if user changed it, then push to firebase
                    if(fileName.isNotBlank() && fileName != csvName.removeSuffix(".csv")){
                        trial.csv.renameLastFile(fileName)
                    }
                    trial.saveTrialToFirebase(user, notes, markCount)
                    onReturn()
                },
                shape = RoundedCornerShape(12.dp),
                colors = ButtonDefaults.buttonColors(containerColor = ExoGreen),
                modifier = Modifier.fillMaxWidth()
            ){
                Text(language.text("保存并返回", "Save & Return"), fontWeight = FontWeight.Bold)
            }
            Spacer(Modifier.height(10.dp))
            OutlinedButton(onClick = { showDiscard = true },
                shape = RoundedCornerShape(12.dp),
                modifier = Modifier.fillMaxWidth()) {
                Text(language.text("丢弃数据", "Discard Data"), color = ExoRed)
            }
        }
    }
}

//small helper for the file details rows
@Composable
private fun FileInfoRow(label: String, value: String) {
    Row(modifier = Modifier.fillMaxWidth().padding(vertical = 3.dp)) {
        Text(label, color = GrayText, fontSize = 14.sp, modifier = Modifier.weight(1f))
        Text(value, color = Color.White, fontSize = 14.sp, fontFamily = FontFamily.Monospace)
    }
}
